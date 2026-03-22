#include <iostream>
#include <ctime>
#include "dz1.cpp"

void test_of_usual_pointer(unsigned int count_of_pointers) {
    clock_t start = clock();

    for (unsigned int i = 0; i < count_of_pointers; i++) {
        int* p = new int(i);
        *p += 1;
        delete p;
    }

    clock_t end = clock();
    std::cout << "\nUsual pointers: "
        << (double)(end - start) / CLOCKS_PER_SEC
        << " Sec.\n";
}

void test_smart_pointer(unsigned int count_of_pointers) {
    clock_t start = clock();

    for (unsigned int i = 0; i < count_of_pointers; i++) {
        SmartP<int> p(new int(i));
        *p += 1;
    }

    clock_t end = clock();
    std::cout << "\nSmart pointers: "
        << (double)(end - start) / CLOCKS_PER_SEC
        << " Sec.\n";
}

int main() {
    std::cout << "======== SMARTP TESTS ========\n" << std::endl;

    // ===== TEST 1: Creating a simple pointer =====
    std::cout << "TEST 1: Creating SmartP<int> with value 10" << std::endl;
    SmartP<int> p1(new int(10));
    std::cout << "  Value: " << *p1 << std::endl;
    std::cout << "  Reference count: " << p1.get_count() << std::endl;
    std::cout << "  EXPECTED: 10, 1" << std::endl << std::endl;

    // ===== TEST 2: Pointer copying =====
    std::cout << "TEST 2: Copying p2 = p1" << std::endl;
    SmartP<int> p2 = p1;
    std::cout << "  p1 references: " << p1.get_count() << std::endl;
    std::cout << "  p2 references: " << p2.get_count() << std::endl;
    std::cout << "  EXPECTED: 2, 2" << std::endl << std::endl;

    // ===== TEST 3: More copying =====
    std::cout << "TEST 3: Copying p3 = p2" << std::endl;
    SmartP<int> p3 = p2;
    std::cout << "  p1 references: " << p1.get_count() << std::endl;
    std::cout << "  p2 references: " << p2.get_count() << std::endl;
    std::cout << "  p3 references: " << p3.get_count() << std::endl;
    std::cout << "  Value: " << *p1 << std::endl;
    std::cout << "  EXPECTED: 3, 3, 3, 10" << std::endl << std::endl;

    // ===== TEST 4: Resetting p2 =====
    std::cout << "TEST 4: Calling p2.reset()" << std::endl;
    p2.reset();
    std::cout << "  p1 references: " << p1.get_count() << std::endl;
    std::cout << "  p2 references: " << p2.get_count() << std::endl;
    std::cout << "  p3 references: " << p3.get_count() << std::endl;
    std::cout << "  EXPECTED: 2, 0, 2" << std::endl << std::endl;

    // ===== TEST 5: Resetting p1 =====
    std::cout << "TEST 5: Calling p1.reset()" << std::endl;
    p1.reset();
    std::cout << "  p1 references: " << p1.get_count() << std::endl;
    std::cout << "  p3 references: " << p3.get_count() << std::endl;
    std::cout << "  p3 value: " << *p3 << std::endl;
    std::cout << "  EXPECTED: 0, 1, 10" << std::endl << std::endl;

    // ===== TEST 6: New pointer with value =====
    std::cout << "TEST 6: Creating SmartP<int> with value 42" << std::endl;
    SmartP<int> p4(new int(42));
    std::cout << "  Value: " << *p4 << std::endl;
    std::cout << "  Reference count: " << p4.get_count() << std::endl;
    std::cout << "  EXPECTED: 42, 1" << std::endl << std::endl;

    // ===== TEST 7: Creating an array =====
    std::cout << "TEST 7: Creating array of 5 elements (true = array)" << std::endl;
    SmartP<int> arr1(new int[5], true);
    for (int i = 0; i < 5; i++) {
        arr1[i] = i * 10;
    }
    std::cout << "  Array elements: ";
    for (int i = 0; i < 5; i++) {
        std::cout << arr1[i] << " ";
    }
    std::cout << std::endl;
    std::cout << "  Reference count: " << arr1.get_count() << std::endl;
    std::cout << "  EXPECTED: 0 10 20 30 40 , 1" << std::endl << std::endl;

    // ===== TEST 8: Copying array =====
    std::cout << "TEST 8: Copying arr2 = arr1" << std::endl;
    SmartP<int> arr2 = arr1;
    std::cout << "  arr1 references: " << arr1.get_count() << std::endl;
    std::cout << "  arr2 references: " << arr2.get_count() << std::endl;
    std::cout << "  arr2 elements: ";
    for (int i = 0; i < 5; i++) {
        std::cout << arr2[i] << " ";
    }
    std::cout << std::endl;
    std::cout << "  EXPECTED: 2, 2, 0 10 20 30 40" << std::endl << std::endl;

    // ===== TEST 9: Modifying through copy =====
    std::cout << "TEST 9: Modifying arr2[2] = 999" << std::endl;
    arr2[2] = 999;
    std::cout << "  arr1[2]: " << arr1[2] << std::endl;
    std::cout << "  arr2[2]: " << arr2[2] << std::endl;
    std::cout << "  EXPECTED: 999, 999 (same array, two references)" << std::endl << std::endl;

    // ===== TEST 10: Resetting array =====
    std::cout << "TEST 10: Calling arr1.reset()" << std::endl;
    arr1.reset();
    std::cout << "  arr1 references: " << arr1.get_count() << std::endl;
    std::cout << "  arr2 references: " << arr2.get_count() << std::endl;
    std::cout << "  EXPECTED: 0, 1" << std::endl << std::endl;

    // ===== TEST 11: Resetting array with new value =====
    std::cout << "TEST 11: arr2.reset() and p3.reset()" << std::endl;
    arr2.reset();
    p3.reset();
    std::cout << "  arr2 references: " << arr2.get_count() << std::endl;
    std::cout << "  p3 references: " << p3.get_count() << std::endl;
    std::cout << "  EXPECTED: 0, 0" << std::endl << std::endl;

    // ===== PERFORMANCE TEST =====
    std::cout << "TEST 12-13: Performance comparison" << std::endl;
    test_of_usual_pointer(1000000);
    test_smart_pointer(1000000);

    std::cout << "\n======== ALL TESTS COMPLETED ========" << std::endl;

    return 0;
}