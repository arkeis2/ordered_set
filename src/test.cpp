
#include "Map.hpp"
#include <string>
#include <iostream>
#include <cassert>
#include <vector>

template class Map<int>;
template class Map<std::string>;


int main() {
  {
    Map<int> myMap;

    // Insert some key-value pairs
    myMap.insert(1);
    myMap.insert(3);
    myMap.insert(2);
    myMap.insert(0);

    assert(myMap.getSize() == 4);

    myMap.remove(2); // removing leaf node
    assert(! myMap.contains(2));
    assert(myMap.getSize() == 3);

    //check removing unexisting val does not change size
    myMap.remove(4);
    assert(myMap.getSize() == 3);

    myMap.insert(2);
    myMap.remove(3); // removing node with one child
    assert(! myMap.contains(3));

    myMap.inorder([](const int& val) {
        std::cout << "val: " << val << std::endl;
    });

    assert(myMap.contains(0));
    assert(myMap.contains(1));
    assert(myMap.contains(2));
    assert(! myMap.contains(4));

    myMap.remove(0); // removing node with two children
    assert(! myMap.contains(0));

    myMap.clear();

    assert (myMap.getSize() == 0);
  }
  {
    Map<std::string> strMap;

    strMap.remove("dummy"); // should not crash

    strMap.insert("Hello");
    strMap.insert("World");
    strMap.insert("Test");

    strMap.inorder([](const std::string& val) {
        std::cout << "val: " << val << std::endl;
    });

    assert(strMap.contains("Hello"));
    assert(strMap.contains("World"));
    assert(strMap.contains("Test"));
    assert(! strMap.contains("NotFound"));

    strMap.insert("Hello");
    assert(strMap.getSize() == 3);
  }
  {
    // test for root removal
    Map<int> myMap;
    myMap.insert(1);
    myMap.insert(2);
    myMap.insert(0);
    myMap.remove(1);
    assert(! myMap.contains(1));
    assert(myMap.contains(0));
    assert(myMap.contains(2));

    myMap.inorder([](const int& val) {
        std::cout << "val: " << val << std::endl;
    });
  }
  {
    // test iterator constructor
    std::vector<int> values = {1, 2, 3, 4, 5};
    Map<int> myMap(values.begin(), values.end());
    // test copy constructor
    Map<int> copyMap=myMap;
    assert(copyMap.getSize() == 5);
    for (int i: values) {
        assert(copyMap.contains(i));
    }
    assert(myMap.getSize() == 5);
    for (int i: values) {
        assert(myMap.contains(i));
    }

  }
  {
    // stress test with many insertions and removals
    Map<int> myMap;
    const int N = 1000;

    for (int i = 0; i < N; ++i) {
        myMap.insert(i / 2 + 500 * (i%2)); // insert 0, 500, 1, 501, 2, 502, ...
    }
    assert(myMap.getSize() == N);
    for (int i = 0; i < N; i += 2) {
        myMap.remove(i);
    }
    assert(myMap.getSize() == N / 2);
    for (int i = 0; i < N; ++i) {
        if (i % 2 == 0) {
            assert(! myMap.contains(i));
        } else {
            assert(myMap.contains(i));
        }
    }
  }
    /*
    myMap.insert(2, "Two");
    myMap.insert(3, "Three");

    // Retrieve values
    std::cout << "Key 1: " << myMap.get(1) << std::endl; // Output: One
    std::cout << "Key 2: " << myMap.get(2) << std::endl; // Output: Two
    std::cout << "Key 3: " << myMap.get(3) << std::endl; // Output: Three

    // Update a value
    myMap.insert(2, "Two Updated");
    std::cout << "Key 2 after update: " << myMap.get(2) << std::endl; // Output: Two Updated

    // Remove a key-value pair
    myMap.remove(1);
    try {
        std::cout << "Key 1 after removal: " << myMap.get(1) << std::endl; // Should throw an exception
    } catch (const std::out_of_range& e) {
        std::cout << e.what() << std::endl; // Output: Key not found
    }

    */
    return 0;
}
