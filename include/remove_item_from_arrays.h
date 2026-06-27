#pragma once
#include "ISolution.h"

namespace remove_item_from_arrays
{
class Solution : public ISolution
{
public:
   void run_tests() override;

private:
   void initialze(std::initializer_list<int> i_data);
   void reset();
   bool remove_items(size_t index, size_t count = 1);
   void print() const;

private:
   std::vector<int> data;
};

utils::unique_ref<ISolution> make_solution();
}