#pragma once
#include <cstdio>
#define F(text) (text)
inline char* ultoa(unsigned long value, char* buffer, int) {
  std::sprintf(buffer, "%lu", value);
  return buffer;
}
inline char* ltoa(long value, char* buffer, int) {
  std::sprintf(buffer, "%ld", value);
  return buffer;
}
