/*
MIT License

Copyright (c) 2020 Rémi Lavergne

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/

#pragma once

#include <functional>
#include <source_location>
#include "MinHook.h"

template <typename T>
inline T* offsetPtr(void* ptr, int offset) {
  return (T*)(((char*)ptr) + offset);
}

#define SHOW(VAR) "\"" #VAR "\"={" << VAR << "}"

consteval int line(std::source_location loc = std::source_location::current()) {
  return loc.line();
}

template <typename F, int Id = 0>
struct Hook {};
template <typename R, typename... A, int Id>
struct Hook<R(A...), Id> {
  using func = R(A...);
  using hook_function = std::function<R(R (*)(A...), A...)>;

  inline static hook_function static_hook = {};
  inline static func* orig = nullptr;
  inline static constexpr int id = Id;

  static R c_hook(A... args) { return static_hook(orig, args...); }

  static bool hook(void* addr, hook_function f) {
    static_hook = f;
    MH_CreateHook(addr, (void*)c_hook, (void**)&orig);
    MH_QueueEnableHook(addr);
    return true;
  };
};
