#pragma once
#include <vector>

class my_class {
public: 
    my_class()=default;
    my_class(int size, int init);   
    void set_vec(int ele);
    std::vector<int> get_vec () const;
    bool comp_sum_size () const;
private:
    std::vector<int> vec;
    int get_sum() const;
};