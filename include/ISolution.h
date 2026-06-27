#pragma once
#include "interface.h"

class ISolution : virtual public interface
{
public:
   virtual void run_tests() = 0;
};