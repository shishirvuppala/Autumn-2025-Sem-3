// DO NOT MODIFY ANYTHING IN THIS FILE

#include"skip-list.h"

#include <iostream>
#include <ctime>
#include <chrono>
#include <cstdlib>

using namespace chrono;
using namespace std;

template<typename Func>
long long measureTime(Func f) {
    auto start = high_resolution_clock::now();
    f();
    auto end = high_resolution_clock::now();
    return duration_cast<milliseconds>(end - start).count();
}


void testcase_handler(skipList &list){
    while(true){
        string command;
        cin >> command;
        if(command == "INSERT"){
            int data;
            cin >> data;

            if(list.insert(data)){
                cout << "Element " << data << " inserted successfully.\n";
            }
            else{
                cout << "Element " << data << " already exists.\n";
            }
        }
        else if(command == "REMOVE"){
            int data;
            cin >> data;

            if(list.remove(data)){
                cout << "Element " << data << " deleted successfully."<<endl;
            }
            else{
                cout << "Element " << data << " not found."<<endl;
            }
        }
        else if(command == "SEARCH"){
            int data;
            cin >> data;
            
            if(list.search(data)){
                cout << "Element " << data << " found.\n";
            }
            else{
                cout << "Element " << data << " not found.\n";
            }
        }
        else if(command == "DISPLAY"){
            list.display();
        }
        else if(command == "QUIT"){
            break;
        }
        else{
            cout << "Invalid command." << endl;
        }
    }
}

void time_plot_handler(int max_level){
    skipList list(max_level);
    long long time_taken = measureTime([&]() {
        testcase_handler(list);
    });
    cerr << max_level << " " << time_taken  << endl;
}


int main(int argc, char** argv){
    if (argc > 1) {
        if (freopen(argv[1], "r", stdin) == nullptr)
        {
            std::cerr << "Error: Could not open input file " << argv[1] << std::endl;
            return 1;
        }
    }
    int MAX_LEVEL;
    srand(293);
    cin >> MAX_LEVEL;
    skipList list(MAX_LEVEL);
    long long time_taken = measureTime([&]() {
      testcase_handler(list);
    });
    cout << "Number of accesses of Node data: " <<Node::getAccessCounter() <<endl;
    cerr << "MAX LEVEL: " << MAX_LEVEL << " Time taken: " << time_taken << " ms, " << endl;

}
