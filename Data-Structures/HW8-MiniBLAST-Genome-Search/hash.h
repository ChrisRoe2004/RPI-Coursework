//CREDIT TO THE ENTIRE THING HERE FROM LAB 11

#ifndef __hash_h_
#define __hash_h_
// The set class as a hash table instead of a binary search tree.  The
// primary external difference between ds_set and ds_hashset is that
// the iterators do not step through the hashset in any meaningful
// order.  It is just the order imposed by the hash function.
#include <iostream>
#include <list>
#include <string>
#include <vector>
#include <algorithm>

// The ds_hashset is templated over both the type of key and the type
// of the hash function, a function object.
class ds_hashset {
private:
  // =================================================================
  // HASH SET REPRESENTATION
  std::vector< std::pair<std::string,std::vector<int>> >  m_table;  // actual table
  unsigned int m_size;                        // number of keys
  int filled = 0;

public:

float occupancy = 0.5;

  // =================================================================
  // HASH SET IMPLEMENTATION
  
  // Constructor for the table accepts the size of the table.  Default
  // constructor for the hash function object is implicitly used.
  ds_hashset(unsigned int init_size = 100) {
    m_size = std::max(1u, init_size);
    std::vector<int> bs{-2};
    
    std::vector<std::pair<std::string, std::vector<int>>> tempPairVec(m_size, {"", bs});
    m_table = tempPairVec;
  }
  
  // Copy constructor just uses the member function copy constructors.
  ds_hashset(const ds_hashset& old) 
    : m_table(old.m_table), m_size(old.m_size), filled(old.filled), occupancy(old.occupancy) {}

  ~ds_hashset() {}

  ds_hashset& operator=(const ds_hashset& old) {
    if (&old != this) {
      this->m_table = old.m_table;
      this->m_size = old.m_size;
      this->filled = old.filled;
      this->occupancy = old.occupancy;
    }
    return *this;
  }

  unsigned int size() const { return m_size; }


//hashing
//implementation based on
//https://dev.to/muiz6/string-hashing-in-c-1np3
//I modifeid it by typecasting the letter
    unsigned int hashing (const std::string& s) {
        unsigned long long hash = 0;
        unsigned long long power = 1;
        for (unsigned char c : s) {
            hash += c * power;
            power *= 31;
        }
        return hash % m_size;
    }

  // Insert the key if it is not already there.
    void insert(int pos, std::string s) {
        unsigned int index = hashing(s);
        while (m_table[index].first != "") {

            //same kmer
            if (m_table[index].first == s) {
                m_table[index].second.push_back(pos);

                return;
            }

            //if it reached the end, set indec to 0 and continue
            if (index == m_size - 1) {
                index = 0;
                continue;
            }

            //increment
            index++;
            
        }

        //if empty, fill the pair
        m_table[index].first = s;
        m_table[index].second.clear();
        m_table[index].second.push_back(pos);

        //add to filled
        filled++;

        //rehash if it is too big
        if (static_cast<double>(filled)/m_size > occupancy || filled == m_size) {
            rehash_table(m_size*2);
        }

    }

    //find, returns a pointer to the pair
    std::pair<std::string,std::vector<int>>* find(std::string s) {
        
        //get the index
        unsigned int index = hashing(s);

        //search until an empty slot or a complete circuit
        for (unsigned int count = 0; count < m_size; count++) {
            if (m_table[index].first.empty()) return nullptr;
            if (m_table[index].first == s) return &m_table[index];
            index = (index + 1) % m_size;
        }

        //if nothing found return nullptr
        return nullptr;
        
    }

    

private:

    //rehash the table
  void rehash_table(unsigned int new_size) {
    
    //set the new size
    m_size = new_size;
    filled = 0;

    //temp table and int vector
    std::vector< std::pair<std::string,std::vector<int>> >  m_table2 = m_table;
    std::vector<int> bs{};

    //set the table to the new
    m_table = std::vector<std::pair<std::string, std::vector<int>>>(m_size, {"", bs});
    
    //fill the table
    for (unsigned int x = 0; x < m_table2.size(); x++) {
        if (m_table2[x].first != "") {
            for (unsigned int y = 0; y < m_table2[x].second.size(); y++) {
                insert(m_table2[x].second[y], m_table2[x].first);
            }
        }
    }

  }
};
#endif
