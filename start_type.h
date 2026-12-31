#pragma once
// Why did the Wi-Fi chip (BK7231N) start?
// 0 = the power came back
// 5 = the power was gone for only a moment
extern "C" int bk_misc_get_start_type();
static inline bool power_was_cut() {
  int t = bk_misc_get_start_type() & 0xFF;
  return t == 0 || t == 5;
}
