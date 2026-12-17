#pragma once
// Minimal std::format replacement so the project builds as C++17.
// Supports "{}" and "{:[<>][+][0][width][.precision][f]}" for integers, floating point,
// strings and chars, which is every format spec the project uses.

#include <cstdio>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <string_view>
#include <type_traits>

namespace sf {
namespace fmt_detail {

struct Spec {
  char align = 0;  // '<', '>' or 0 (default: left for text, right for numbers)
  bool plus = false;
  bool zero = false;
  int width = 0;
  int precision = -1;
  char type = 0;
};

inline Spec parse_spec(std::string_view s) {
  Spec sp;
  std::size_t i = 0;
  if (i < s.size() && (s[i] == '<' || s[i] == '>')) sp.align = s[i++];
  if (i < s.size() && s[i] == '+') { sp.plus = true; ++i; }
  if (i < s.size() && s[i] == '0') { sp.zero = true; ++i; }
  while (i < s.size() && s[i] >= '0' && s[i] <= '9') sp.width = sp.width * 10 + (s[i++] - '0');
  if (i < s.size() && s[i] == '.') {
    ++i;
    sp.precision = 0;
    while (i < s.size() && s[i] >= '0' && s[i] <= '9') sp.precision = sp.precision * 10 + (s[i++] - '0');
  }
  if (i < s.size()) sp.type = s[i++];
  if (i != s.size()) throw std::invalid_argument("fmt: unsupported format spec");
  return sp;
}

inline std::string pad(std::string text, const Spec& sp, bool numeric) {
  const std::size_t w = static_cast<std::size_t>(sp.width);
  if (text.size() >= w) return text;
  const std::size_t gap = w - text.size();
  if (numeric && sp.zero) {
    const std::size_t sign = (!text.empty() && (text[0] == '-' || text[0] == '+')) ? 1 : 0;
    text.insert(sign, gap, '0');
    return text;
  }
  const bool right = sp.align == '>' || (sp.align == 0 && numeric);
  return right ? std::string(gap, ' ') + text : text + std::string(gap, ' ');
}

template <typename T>
std::string to_text(const Spec& sp, const T& v) {
  if constexpr (std::is_same_v<T, bool>) {
    return pad(v ? "true" : "false", sp, false);
  } else if constexpr (std::is_same_v<T, char>) {
    return pad(std::string(1, v), sp, false);
  } else if constexpr (std::is_integral_v<T>) {
    std::string t = std::to_string(v);
    if (sp.plus && v >= 0) t.insert(t.begin(), '+');
    return pad(std::move(t), sp, true);
  } else if constexpr (std::is_floating_point_v<T>) {
    char buf[64];
    const double d = static_cast<double>(v);
    const char* flag = sp.plus ? "+" : "";
    if (sp.precision >= 0 || sp.type == 'f') {
      std::snprintf(buf, sizeof buf, (std::string("%") + flag + ".*f").c_str(),
                    sp.precision < 0 ? 6 : sp.precision, d);
    } else {
      std::snprintf(buf, sizeof buf, (std::string("%") + flag + ".17g").c_str(), d);
      // Shortest representation that round-trips, like std::format's default.
      for (int p = 1; p <= 17; ++p) {
        char trial[64];
        std::snprintf(trial, sizeof trial, (std::string("%") + flag + ".*g").c_str(), p, d);
        double back = 0;
        std::sscanf(trial, "%lf", &back);
        if (back == d) { std::snprintf(buf, sizeof buf, "%s", trial); break; }
      }
    }
    return pad(buf, sp, true);
  } else {
    std::string_view sv(v);
    std::string t(sv);
    if (sp.precision >= 0 && static_cast<std::size_t>(sp.precision) < t.size()) t.resize(static_cast<std::size_t>(sp.precision));
    return pad(std::move(t), sp, false);
  }
}

template <typename T>
auto normalize(const T& v) {
  if constexpr (std::is_convertible_v<const T&, std::string_view> && !std::is_arithmetic_v<T>) {
    return std::string(std::string_view(v));
  } else if constexpr (std::is_enum_v<T>) {
    return static_cast<std::underlying_type_t<T>>(v);
  } else if constexpr (std::is_same_v<T, unsigned char> || std::is_same_v<T, signed char>) {
    return static_cast<int>(v);
  } else {
    return v;
  }
}

}  // namespace fmt_detail

template <typename... Args>
std::string format(std::string_view f, const Args&... args) {
  std::string out;
  std::size_t next = 0;
  // Render lazily: each argument is turned into text when its placeholder is parsed.
  auto render = [&](std::size_t index, const fmt_detail::Spec& sp) -> std::string {
    std::size_t k = 0;
    std::string result;
    bool found = false;
    ((k++ == index ? (result = fmt_detail::to_text(sp, fmt_detail::normalize(args)), found = true) : false), ...);
    if (!found) throw std::invalid_argument("fmt: not enough arguments");
    return result;
  };
  for (std::size_t i = 0; i < f.size(); ++i) {
    const char c = f[i];
    if (c == '{') {
      if (i + 1 < f.size() && f[i + 1] == '{') { out += '{'; ++i; continue; }
      // Find the matching '}' (placeholders may nest: "{:<{}}" takes the width from an argument).
      std::size_t close = i + 1;
      for (int depth = 1; close < f.size(); ++close) {
        if (f[close] == '{') ++depth;
        else if (f[close] == '}' && --depth == 0) break;
      }
      if (close >= f.size()) throw std::invalid_argument("fmt: unterminated placeholder");
      std::string_view inside = f.substr(i + 1, close - i - 1);
      fmt_detail::Spec sp;
      const std::size_t value_index = next++;
      if (!inside.empty()) {
        if (inside[0] != ':') throw std::invalid_argument("fmt: indexed placeholders unsupported");
        std::string spec_text;
        std::string_view body = inside.substr(1);
        for (std::size_t k = 0; k < body.size(); ++k) {
          if (body[k] == '{' && k + 1 < body.size() && body[k + 1] == '}') {
            spec_text += render(next++, fmt_detail::Spec{});
            ++k;
          } else {
            spec_text += body[k];
          }
        }
        sp = fmt_detail::parse_spec(spec_text);
      }
      out += render(value_index, sp);
      i = close;
    } else if (c == '}') {
      if (i + 1 < f.size() && f[i + 1] == '}') { out += '}'; ++i; continue; }
      throw std::invalid_argument("fmt: unmatched '}'");
    } else {
      out += c;
    }
  }
  return out;
}

}  // namespace sf
