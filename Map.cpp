/*Title: Map.cpp
  Author: Prof. Dixon
  Date: 4/17/2025
  Description: This class defines the Map class
  Map is a templated associative container that stores
  key–value pairs in sorted order using a singly linked
  list, supporting insertion, lookup, update, and removal
  with O(n) traversal.
*/
#ifndef MAP_H
#define MAP_H

#include <iostream>
#include <stdexcept>
#include "Node.cpp"
using namespace std;

template <typename K, typename V>
class Map {
public:
  // Name: Map()
  // Description: Default constructs an empty map.
  // Preconditions: None.
  // Postconditions: m_head is set to nullptr; m_size is initialized to 0.
  Map();
  // Name: ~Map()
  // Description: Destroys the map, freeing all nodes.
  // Preconditions: None.
  // Postconditions: All nodes are deleted; m_head is nullptr; m_size is 0.
  ~Map();
  // Name: Map(const Map& other)
  // Description: Copy constructor; deep copies another map’s contents.
  // Preconditions: other must be a valid Map<K,V>.
  // Postconditions: This map contains the same key/value pairs, in order.
  Map(const Map& other);
  // Name: operator=(const Map& other)
  // Description: Assignment operator; clears this map and deep copies other.
  // Preconditions: other is a valid Map<K,V>; self-assignment is handled.
  // Postconditions: This map contains a copy of other’s elements.
  Map<K,V>& operator=(const Map& other);
  // Name: Insert(const K& key, const V& value)
  // Description: Inserts or updates a key → value pair, keeping
  //              nodes ordered by key.
  // Preconditions: key and value are valid; map may be empty.
  // Postconditions: New node inserted at sorted position, or
  //                 existing node’s value updated; m_size adjusted.
  void Insert(const K& key, const V& value);
  // Name: Update(const K& key, const V& value)
  // Description: Changes the value for an existing key.
  // Preconditions: key must exist in the map.
  // Postconditions: Corresponding node’s value is set to
  //                 value; throws out_of_range if key not found.
  void Update(const K& key, const V& value);
  // Name: ValueAt(const K& key) const
  // Description: Retrieves a const reference to the value for key.
  // Preconditions: key must exist in the map.
  // Postconditions: Returns reference to the value;
  //                 throws out_of_range if not found.
  const V& ValueAt(const K& key) const;
  // Name: At(const K& key) const
  // Description: Returns a pointer to the node for key.
  // Preconditions: key must exist in the map.
  // Postconditions: Returns pointer to the Node<K,V>;
  //                 throws out_of_range if not found.
  Node<K,V>* At(const K& key) const;
  // Name: GetSize() const
  // Description: Reports the number of key‑value pairs in the map.
  // Preconditions: None.
  // Postconditions: Returns the value of m_size.
  int GetSize() const;
  // Name: IsEmpty() const
  // Description: Checks whether the map contains no elements.
  // Preconditions: None.
  // Postconditions: Returns true if m_size == 0
  //                 (m_head == nullptr); false otherwise.
  bool IsEmpty() const;
  // Name: Display() const
  // Description: Prints each key:value pair to cout, one per line.
  // Preconditions: ostream cout is available.
  // Postconditions: Map contents are written to standard output.
  void Display() const;
  // Name: operator<<
  // Description: Streams all key:value pairs into os, one per line.
  // Preconditions: os is a valid ostream; map is a valid Map<K,V>.
  // Postconditions: os contains serialized map contents;
  //                returns os by reference.
  // PROVIDED
  friend ostream& operator<<(ostream& os, const Map<K, V>& map){
    Node<K,V>* current = map.m_head;
    while (current != nullptr) {
      os << current->GetKey() << ": " << current->GetValue() << endl;
      current = current->GetNext();
    }
    return os;
  }
private:
  // Name: Clear()
  // Description: Deletes all nodes in the linked list,
  //              freeing their memory and resetting the map.
  // Preconditions: None.
  // Postconditions: All dynamically allocated nodes are deleted;
  //                 m_head is set to nullptr; m_size is reset to 0.
  void Clear();  
  Node<K,V>* m_head; //Pointer to the first node in the Map
  int m_size; //Tracks the size of the Map (number of nodes)
};
#endif
//********IMPLEMENT MAP.CPP HERE DUE TO TEMPLATED CLASS*********


// Name: Map()
// Description: Default constructs an empty map.
// Preconditions: None.
// Postconditions: m_head is set to nullptr; m_size is initialized to 0.
template <typename K, typename V>
Map<K, V>::Map(){
  
  //sets default variables
  m_head = nullptr;
  m_size = 0;
}

// Name: ~Map()
// Description: Destroys the map, freeing all nodes.
// Preconditions: None.
// Postconditions: All nodes are deleted; m_head is nullptr; m_size is 0.
template <typename K, typename V>
Map<K, V>::~Map(){

  //calls clear, which is a type of destructor
  Clear();
}

// Name: Map(const Map& other)
// Description: Copy constructor; deep copies another map’s contents.
// Preconditions: other must be a valid Map<K,V>.
// Postconditions: This map contains the same key/value pairs, in order.
template <typename K, typename V>
Map<K, V>::Map(const Map& other){

  //variables
  m_head = nullptr;
  m_size = 0;
  Node<K, V> *temp = other.m_head;

  //inserts everything into the map into the copy constructor
  while(temp != nullptr){
    Insert(temp->GetKey(), temp->GetValue());
    temp = temp->GetNext();
  }
}

// Name: operator=(const Map& other)
// Description: Assignment operator; clears this map and deep copies other.
// Preconditions: other is a valid Map<K,V>; self-assignment is handled.
// Postconditions: This map contains a copy of other’s elements.
template <typename K, typename V>
Map<K,V>& Map<K,V>::operator=(const Map& other){
  
  //variables
  Node<K, V> *temp = other.m_head;

  //return statements
  if(this == &other){
    return *this;
  }

  //clears
  Clear();

  //inserts everything in the map
  while(temp != nullptr){
    Insert(temp->GetKey(), temp->GetValue());
    temp = temp->GetNext();
  }

  return *this;
}

// Name: Insert(const K& key, const V& value)
// Description: Inserts or updates a key → value pair, keeping
//              nodes ordered by key.
// Preconditions: key and value are valid; map may be empty.
// Postconditions: New node inserted at sorted position, or
//                 existing node’s value updated; m_size adjusted.
template<typename K, typename V>
void Map<K,V>::Insert(const K& key, const V& value){

    //creates new node
    Node <K, V> *temp = new Node<K, V>(key, value);
    
    //positions node at the front of the linked list
    if(IsEmpty()){
      m_head = temp;
    }

    //positions node at the end of the linked list if there is another item
    else{

        //variables
        Node <K, V> *curr = m_head;
        Node <K, V> *prev = m_head;

        //iterates through list
        while(curr != nullptr && temp->GetKey() > curr->GetKey()){
          prev = curr;
          curr = curr->GetNext();
          
        }
    
        //if the current is equal to the head
        if(curr == m_head){
          temp->SetNext(curr);
          m_head = temp;
        }

        //if the current is equal to a nullptr
        else if(curr == nullptr){
          prev->SetNext(temp);
        }

        //everything else
        else{
          prev->SetNext(temp);
          temp->SetNext(curr);
        }
    }

    //adds to the size
    m_size++;
  }

// Name: Update(const K& key, const V& value)
// Description: Changes the value for an existing key.
// Preconditions: key must exist in the map.
// Postconditions: Corresponding node’s value is set to
//                 value; throws out_of_range if key not found.
template<typename K, typename V>
void Map<K,V>::Update(const K& key, const V& value){

  //variables
  Node<K, V> *curr = m_head;


  //while loop to iterate through list
  while(curr != nullptr){
    
    //sets value if the key is equal to the current key
    if(key == curr->GetKey()){
      curr->SetValue(value);
      return;
    }

    //sets curr to the next
    curr = curr->GetNext();
  }

  //throw statement
  throw out_of_range("Not Found");
}

// Name: ValueAt(const K& key) const
// Description: Retrieves a const reference to the value for key.
// Preconditions: key must exist in the map.
// Postconditions: Returns reference to the value;
//                 throws out_of_range if not found.
template<typename K, typename V>
const V& Map<K,V>::ValueAt(const K& key) const{
  
  //variables
  Node<K, V> *temp = m_head;
  
  //throws out of range if m_head is a nullptr
  if(IsEmpty()){
    throw out_of_range("Not Found");
  }

  //while loop to iterate through linked list
  while(temp != nullptr){

    //returns key value
    if(temp->GetKey() == key){
      return temp->GetValue();
    }
    
    //sets temp to the next in the list
    temp = temp->GetNext();
  }

  //throws out of range
  throw out_of_range("Not Found");
}

// Name: At(const K& key) const
// Description: Returns a pointer to the node for key.
// Preconditions: key must exist in the map.
// Postconditions: Returns pointer to the Node<K,V>;
//                 throws out_of_range if not found.
template<typename K, typename V>
Node<K,V>* Map<K,V>::At(const K& key) const{
  
  //varaibles
  Node<K, V> *temp = m_head;
  
  //while loop to iterate through list
  while(temp != nullptr){
    
    //returns temp if the keys are equal
    if(temp->GetKey() == key){
      return temp;
    }

    //sets temp to the next temp
    temp = temp->GetNext();
    }

  //throws out of range
  throw out_of_range("Not Found");
}

// Name: GetSize() const
// Description: Reports the number of key‑value pairs in the map.
// Preconditions: None.
// Postconditions: Returns the value of m_size.
template<typename K, typename V>
int Map<K,V>::GetSize() const{return m_size;}


// Name: IsEmpty() const
// Description: Checks whether the map contains no elements.
// Preconditions: None.
// Postconditions: Returns true if m_size == 0
//                 (m_head == nullptr); false otherwise.
template<typename K, typename V>
bool Map<K,V>::IsEmpty() const{
  
  //returns true if there are no nodes
  if (m_size == 0){
    return true;
  }

  //returns false if there are
  return false;
}

// Name: Display() const
// Description: Prints each key:value pair to cout, one per line.
// Preconditions: ostream cout is available.
// Postconditions: Map contents are written to standard output.
template<typename K, typename V>
void Map<K,V>::Display() const{

  //prints if there is no head pointer
  if(IsEmpty()){
    cout << "Nothing To Display \n" << endl;
    return;
  }

  //variables
  Node <K, V> *temp = m_head;

  //for loop for displaying text
  while(temp != nullptr){
    cout << temp->GetKey() << ": " << temp->GetValue()<< endl;
    temp= temp->GetNext();
  }

  //print statement
  cout << "\n";
}

// Name: Clear()
// Description: Deletes all nodes in the linked list,
//              freeing their memory and resetting the map.
// Preconditions: None.
// Postconditions: All dynamically allocated nodes are deleted;
//                 m_head is set to nullptr; m_size is reset to 0.
template<typename K, typename V>
void Map<K,V>::Clear(){

  //variables
  Node <K, V> *temp = m_head;

  //while loop to delete all the nodes
  while(temp != nullptr){
      temp = m_head->GetNext();
      delete m_head;
      m_head = temp;
      m_size--;
  }
}