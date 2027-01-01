// SPDX-License-Identifier: GPL-3.0-or-later
#include "icl_template/greeting.hpp"

#include "icl_template/platform.hpp"
#include "icl_template/profiling/zones.hpp"

#include <utility>

namespace icl_template
{

Greeter::Greeter(std::string name) : m_Name(std::move(name)) {}

std::string Greeter::greet() const
{
    ICL_TEMPLATE_PROFILE_ZONE("greeting: build");
    std::string text = "Hello, ";
    text += m_Name;
    text += ", from ";
    text += platform::host_name();
    text += ".";
    return text;
}

} // namespace icl_template
