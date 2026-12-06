// test_interface_test_interface.hpp

#pragma once

#include <iostream>

class TestInterface 
{
  public:
    void print() const
    {
      std::cout << "\nTestInterface::print()" << std::endl;

    }
};

