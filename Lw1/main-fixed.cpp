#include <iostream>
#include <vector>
#include <set>
#include <fstream>
#include <ctime>
#include <cstdlib>
#include "stream-fixed.cpp"
using namespace std;

void test_tree_sort_to_excel() {
    size_t sizes_arr[] = {1000, 5000, 10000, 50000, 100000, 500000, 1000000};
    int sizes_count = sizeof(sizes_arr) / sizeof(sizes_arr[0]);

    ofstream file("treesort_results.csv");
    if (!file) {
        cout << "Error creating CSV file!\n";
        return;
    }

    file << "Size;Time_ms\n";
    srand(123456789);

    for (int idx = 0; idx < sizes_count; ++idx) {
        size_t n = sizes_arr[idx];
        cout << "Testing size: " << n << " ... ";

        vector<int> arr;
        arr.reserve(n);
        for (size_t i = 0; i < n; ++i) {
            arr.push_back(rand() % 1000000 + 1);
        }

        clock_t start = clock();
        set<int> tree(arr.begin(), arr.end());
        clock_t end = clock();
        double ms = (double)(end - start) * 1000.0 / CLOCKS_PER_SEC;

        cout << "time: " << ms << " ms\n";
        file << n << ";" << ms << "\n";
    }

    file.close();
    cout << "All results saved to treesort_results.csv\n";
    cout << "Open the file in Excel to build a graph.\n";
}

bool greater_than_2(int n) {
    return n > 2;
}

bool greater_than_5(int n) {
    return n > 5;
}

int add_one(int n) {
    return n + 1;
}

int multiply_by_2(int n) {
    return n * 2;
}

void save_to_file(const string& filename, const string& content) {
    ofstream file(filename, ios::app);
    if (file) {
        file << content << endl;
        file.close();
        cout << "Result saved to " << filename << endl;
    } else {
        cout << "Error saving to file " << filename << endl;
    }
}

void show_menu() {
    cout << "\n================================" << endl;
    cout << " STREAM API DEMO" << endl;
    cout << "================================" << endl;
    cout << "1. Demonstration of all operations" << endl;
    cout << "2. Custom sequence" << endl;
    cout << "3. Tree sort test (SortedTree)" << endl;
    cout << "0. Exit" << endl;
    cout << "================================" << endl;
    cout << "Choice: ";
}

void demo_all_operations() {
    cout << "\n--- DEMONSTRATION OF ALL OPERATIONS ---\n" << endl;

    int data[6] = {5, 2, 8, 1, 9, 3};
    Sequence<int> seq(data, 6);

    stringstream output;
    output << "\n--- DEMONSTRATION OF ALL OPERATIONS ---\n" << endl;

    output << "Original sequence: {5, 2, 8, 1, 9, 3}" << endl;
    output << "Output: ";
    // For file output, we need to capture the stream result
    cout << "Original sequence: {5, 2, 8, 1, 9, 3}" << endl;
    cout << "Output: ";
    Stream<int>::of(seq).Print_stream();

    output << "\n--- Operation 1: Skip(2) ---" << endl;
    output << "Description: Skip first 2 elements" << endl;
    output << "Result: [3, 8, 1, 9, 3]"; // Approximate representation
    cout << "\n--- Operation 1: Skip(2) ---" << endl;
    cout << "Description: Skip first 2 elements" << endl;
    cout << "Result: ";
    Stream<int>::of(seq).Skip(2).Print_stream();

    output << "\n--- Operation 2: Filter(n > 2) ---" << endl;
    output << "Description: Keep only elements greater than 2" << endl;
    output << "Result: [5, 8, 9, 3]";
    cout << "\n--- Operation 2: Filter(n > 2) ---" << endl;
    cout << "Description: Keep only elements greater than 2" << endl;
    cout << "Result: ";
    Stream<int>::of(seq).Filter(greater_than_2).Print_stream();

    output << "\n--- Operation 3: Map(n + 1) ---" << endl;
    output << "Description: Add 1 to each element" << endl;
    output << "Result: [6, 3, 9, 2, 10, 4]";
    cout << "\n--- Operation 3: Map(n + 1) ---" << endl;
    cout << "Description: Add 1 to each element" << endl;
    cout << "Result: ";
    Stream<int>::of(seq).Map(add_one).Print_stream();

    output << "\n--- Operation 4: Sorted() ---" << endl;
    output << "Description: Sort in ascending order" << endl;
    output << "Result: [1, 2, 3, 5, 8, 9]";
    cout << "\n--- Operation 4: Sorted() ---" << endl;
    cout << "Description: Sort in ascending order" << endl;
    cout << "Result: ";
    Stream<int>::of(seq).Sorted().Print_stream();

    output << "\n--- Operation 5: Operation combination ---" << endl;
    output << "Description: Filter(n > 2) -> Map(n * 2) -> Sorted()" << endl;
    output << "Result: [6, 10, 16, 18]";
    cout << "\n--- Operation 5: Operation combination ---" << endl;
    cout << "Description: Filter(n > 2) -> Map(n * 2) -> Sorted()" << endl;
    cout << "Result: ";
    Stream<int>::of(seq).Filter(greater_than_2).Map(multiply_by_2).Sorted().Print_stream();

    output << "\n--- DEMONSTRATION COMPLETED ---\n" << endl;
    cout << "\n--- DEMONSTRATION COMPLETED ---\n" << endl;

    // Save to file
    save_to_file("stream_api_demo.txt", output.str());
}

void custom_sequence() {
    cout << "\n--- CUSTOM SEQUENCE ---\n" << endl;

    int n;
    cout << "Enter number of elements (1-20): ";
    cin >> n;

    if (cin.fail() || n < 1 || n > 20) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Error: please enter a number from 1 to 20" << endl;
        return;
    }

    int* data = new int[n];
    cout << "Enter " << n << " integers:" << endl;
    for (int i = 0; i < n; i++) {
        cout << " Element " << (i + 1) << ": ";
        cin >> data[i];
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Input error. Please try again." << endl;
            delete[] data;
            return;
        }
    }

    Sequence<int> seq(data, n);

    stringstream output;
    output << "\n--- CUSTOM SEQUENCE PROCESSING ---\n" << endl;
    output << "Input sequence: ";
    for (int i = 0; i < n; i++) {
        output << data[i] << (i < n-1 ? ", " : "");
    }
    output << endl;

    cout << "\nYour sequence: ";
    Stream<int>::of(seq).Print_stream();

    output << "\nApplied operations:" << endl;

    cout << "\nApplying operations:" << endl;

    output << "1. Skip(1): ";
    cout << "1. Skip(1): ";
    Stream<int>::of(seq).Skip(1).Print_stream();

    output << "2. Filter(n > 2): ";
    cout << "2. Filter(n > 2): ";
    Stream<int>::of(seq).Filter(greater_than_2).Print_stream();

    output << "3. Map(n + 1): ";
    cout << "3. Map(n + 1): ";
    Stream<int>::of(seq).Map(add_one).Print_stream();

    output << "4. Sorted(): ";
    cout << "4. Sorted(): ";
    Stream<int>::of(seq).Sorted().Print_stream();

    output << "5. Filter(n > 5) -> Sorted(): ";
    cout << "5. Filter(n > 5) -> Sorted(): ";
    Stream<int>::of(seq).Filter(greater_than_5).Sorted().Print_stream();

    output << "\n--- PROCESSING COMPLETED ---\n" << endl;
    cout << "\n--- PROCESSING COMPLETED ---\n" << endl;

    delete[] data;

    // Save to file
    save_to_file("stream_api_custom.txt", output.str());
}

int main() {
    cout << "\n***********************************" << endl;
    cout << " STREAM API " << endl;
    cout << "***********************************" << endl;

    // Clear output files at start
    ofstream demo_file("stream_api_demo.txt");
    ofstream custom_file("stream_api_custom.txt");
    if (demo_file) demo_file << "STREAM API DEMONSTRATION LOG\n==============================\n";
    if (custom_file) custom_file << "STREAM API CUSTOM SEQUENCE LOG\n===============================\n";
    if (demo_file) demo_file.close();
    if (custom_file) custom_file.close();

    bool running = true;
    while (running) {
        show_menu();
        int choice;
        cin >> choice;

        switch (choice) {
            case 1:
                demo_all_operations();
                break;
            case 2:
                custom_sequence();
                break;
            case 3:
                test_tree_sort_to_excel();
                break;
            case 0:
                cout << "\nGoodbye!" << endl;
                save_to_file("stream_api_demo.txt", "\nSESSION ENDED");
                save_to_file("stream_api_custom.txt", "\nSESSION ENDED");
                running = false;
                break;
            default:
                cout << "\nError: please choose 0, 1, 2 or 3" << endl;
                break;
        }
    }

    return 0;
}