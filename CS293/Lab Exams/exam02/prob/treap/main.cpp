// DO NOT MODIFY ANYTHING IN THIS FILE

#include "treap.h"

#include <iostream>
#include <ctime>
#include <chrono>
#include <cstdlib>
#include <functional>
#include <algorithm>

using namespace std::chrono;
using namespace std;

template<typename Func>
long long measureTime(Func f) {
    auto start = high_resolution_clock::now();
    f();
    auto end = high_resolution_clock::now();
    return duration_cast<milliseconds>(end - start).count();
}


void testcase_handler(){
    vector<Treap*> treaps;
    Treap *T = nullptr;
    while(true){
        string command;
        cin >> command;
        auto check = [&](){
			if(!T){
				cout << "No treap exists. Create one using NEW command.\n";
				return false;
			}
			return true;
        };
        if(command == "QUIT"){
            break;
        }
        else if (command == "NEW"){
            T = new Treap();
            treaps.push_back(T);
            cout << "New Treap created. ID: " << treaps.size()-1 << endl;
        }
        else if (command == "UNITE"){
			T = new Treap();
			for(auto tr : treaps){
				T->root = T->unite(T->root, tr->root);
			}
			treaps.clear();
			treaps.push_back(T);
			if(T->is_treap())
				cout << "All treaps united successfully. New Treap ID: " << treaps.size()-1 << endl;
			else
				cout << "Error: united treap is not a treap. New Treap ID: " << treaps.size()-1 << endl;
        }
        else if(command == "INSERT"){
			int data, priority;
			cin >> data >> priority;
			Node* tmp = new Node(data,priority);
			if(!check()) continue;
			T->insert(T->root, tmp);
			cout << "Element " << data << " inserted successfully.\n";
        }
        else if(command == "ERASE"){
            int data;
            cin >> data;
            if(!check()) continue;
            if(T->erase(T->root, data)){
				cout << "Element " << data << " deleted successfully."<<endl;
            }
            else{
				cout << "Element " << data << " not found."<<endl;
            }
        }
        else if(command == "SEARCH"){
            int data;
            cin >> data;
            if(!check()) continue;
            if(T->search(T->root, data)){
				cout << "Element " << data << " found.\n";
            }
            else{
				cout << "Element " << data << " not found.\n";
            }
        }
        else if(command == "DISPLAY"){
			if(!check()) continue;
				T->display();
        }
        else if(command == "IS_TREAP?"){
			if(!check()) continue;
			if(T->is_treap())
				cout << "Is a treap\n";
			else
				cout << "Error: Is not a treap\n";
        }
        else if(command == "BUILD_SORTED"){
			int n; cin>>n;
			vector<Node*> sorted_nodes(n);
			for(int i = 0; i<n; i++) sorted_nodes[i] = new Node(0, 0);
			for(int i = 0; i<n; i++) cin>>sorted_nodes[i]->x;
			for(int i = 0; i<n; i++) cin>>sorted_nodes[i]->y;
			if(!check()) continue;
			long long time_taken = measureTime([&](){
				T->build_sorted(sorted_nodes);
			});
			if(T->is_treap())
				cout << "build_sorted gave a valid Treap\n";
			else
			{
				cout << "build_sorted DIDN'T GIVE A TREAP\n"; 
			}
			cerr << "build_sorted time taken: " << time_taken << '\n';
        }
        else if(command == "QUIT"){
            break;
        }
        else{
            cout << "Invalid command." << endl;
        }
    }
}

int main(int argc, char** argv){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    if (argc > 1) {
        if (freopen(argv[1], "r", stdin) == nullptr)
        {
			cerr << "Error: Could not open input file " << argv[1] << std::endl;
			return 1;
        }
    }
    long long time_taken = measureTime([&]() {
        testcase_handler();
    });
    cerr << "Time taken: " << time_taken  << endl;
}