/*
 * CS106L Assignment 3: Make a Class
 * Created by Fabio Ibanez with modifications by Jacob Roberts-Baca.
 */
#include <iostream>
#include "class.h"

void sandbox() {
  // STUDENT TODO: Construct an instance of your class!
  my_class yi(3,4);
  if(yi.comp_sum_size()){
    std::cout<<"sum is larger than the size of vec"<<std::endl;
  }
  for(auto& e: yi.get_vec()){
    std::cout<<"element is"<<e<<std::endl;
  }
  yi.set_vec(8);
  for(auto& e: yi.get_vec()){
    std::cout<<"element is"<<e<<std::endl;
  }
}