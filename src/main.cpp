#include "stdafx.h"
#include "remove_item_from_arrays.h"
#include "parse_hrml.h"

int main()
{
    utils::unique_ref<ISolution> solution = parse_hrml::make_solution();
    solution->run_tests();
    return 0;
}