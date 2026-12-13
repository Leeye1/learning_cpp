#include "class.h"

my_class::my_class(int size, int init):vec(size, init){
}

int my_class::get_sum() const{
    int sum=0;
    for(auto& ele: vec){
        sum+=ele;
    }
    return sum;
}


bool my_class::comp_sum_size() const {
    return my_class::get_sum() > static_cast<int>(vec.size());
}

void my_class::set_vec(int ele){
    vec.push_back(ele);
}

std::vector<int> my_class::get_vec() const {
    return vec;
}
