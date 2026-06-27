#pragma once
#include "ISolution.h"

namespace parse_hrml
{
class Solution : public ISolution
{
public:
   void run_tests() override;
};

utils::unique_ref<ISolution> make_solution();
}