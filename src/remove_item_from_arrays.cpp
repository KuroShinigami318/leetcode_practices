#include "stdafx.h"
#include "remove_item_from_arrays.h"

namespace remove_item_from_arrays
{
void Solution::initialze(std::initializer_list<int> i_data)
{
   data = i_data;
}

bool Solution::remove_items(size_t index, size_t count)
{
   if (index >= data.size() || index + count > data.size())
   {
      return false;
   }

   for (index += count; index < data.size(); ++index)
   {
      data[index - count] = data[index];
   }

   while (count-- > 0)
   {
      data.pop_back();
   }

   return true;
}

void Solution::print() const
{
   for (size_t index = 0; index < data.size(); ++index)
   {
      std::cout << utils::Format("{}: {}\t", index, data[index]);
   }
   std::cout << std::endl;
}

void Solution::run_tests()
{
   initialze({ 1, 2, 3, 4, 5 });
   print();
   remove_items(2, 2);
   print();
}

utils::unique_ref<ISolution> make_solution()
{
   return utils::make_unique<Solution>();
}
}