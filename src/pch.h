#pragma once
// 1.2.0: the newer CommonLibSSE-NG pulls in <Windows.h> - keep its min / max macros away from std::min / std::max
#ifndef NOMINMAX
#	define NOMINMAX
#endif
#include <RE/Skyrim.h>
#include <SKSE/SKSE.h>
#include <atomic>
#include <cmath>
#include <cstring>
#include <string>
#include <string_view>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <spdlog/spdlog.h>
