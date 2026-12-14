#include "user.h"

/**
 * Creates a new User with the given name and no friends.
 */
User::User(const std::string& name)
  : _name(name)
  , _friends(nullptr)
  , _size(0)
  , _capacity(0)
{
}

/**
 * Adds a friend to this User's list of friends.
 * @param name The name of the friend to add.
 */
void
User::add_friend(const std::string& name)
{
  if (_size == _capacity) {
    _capacity = 2 * _capacity + 1;
    std::string* newFriends = new std::string[_capacity];
    for (size_t i = 0; i < _size; ++i) {
      newFriends[i] = _friends[i];
    }
    delete[] _friends;
    _friends = newFriends;
  }

  _friends[_size++] = name;
}

/**
 * Returns the name of this User.
 */
std::string
User::get_name() const
{
  return _name;
}

/**
 * Returns the number of friends this User has.
 */
size_t
User::size() const
{
  return _size;
}

/**
 * Sets the friend at the given index to the given name.
 * @param index The index of the friend to set.
 * @param name The name to set the friend to.
 */
void User::set_friend(size_t index, const std::string& name)
{
  _friends[index] = name;
}

/** 
 * Output format: User(name=Alice, friends=[Bob, Charlie])
 * The definitions for your custom operators and special member functions will go here!
 */
std::ostream& operator<<(std::ostream& os, const User& user){
  os << "User(name=" << user._name << ", friends=[";

  for(size_t i=0; i< user._size; i++){
    os << user._friends[i];
    if(i != user._size-1){
      os<< ", ";
    }
  }
  os << "])";
  return os;
}
// Destructor
User::~User(){
    delete[] _friends;
}
// Copy constructor
User::User(const User& user){
  this->_name = user._name;
  this->_size = user._size;
  this->_capacity = user._capacity;
  this->_friends = new std::string[user._capacity]; 
  for(size_t i=0; i< user._size; i++){
    this->_friends[i] = user._friends[i];
  }
}
//Copy assignment
User& User::operator=(const User& user){
  if(this == &user){
    return *this;
  }

  delete[] this->_friends;
  this->_name = user._name;
  this->_capacity = user._capacity;
  this->_size = user._size;

  this->_friends = new std::string[user._capacity];
  for(size_t i=0; i< user._size; i++){
    this->_friends[i] = user._friends[i];
  }
  return *this;
}

User& User::operator+= (User& rhs){
  if (this == &rhs) {
        return *this;
    }

  bool exist=false;
  for(size_t i=0; i< rhs._size; i++){
    if(this->_name!= rhs._friends[i]) {continue;}
    else if(this->_name == rhs._friends[i]) {
      exist=true;
    }
  }
  if(!exist){
    this->add_friend(rhs._name);
    rhs.add_friend(this->_name);
  }
  return *this;
}

bool User::operator<(const User& rhs) const{
  return this->_name < rhs._name ? true:false;
}