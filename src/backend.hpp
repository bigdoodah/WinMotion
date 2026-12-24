// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include <stop_token>
#include "state.hpp"

namespace winmotion::detail {
void run(const Options& options, std::shared_ptr<State> state, std::stop_token stop);
}
