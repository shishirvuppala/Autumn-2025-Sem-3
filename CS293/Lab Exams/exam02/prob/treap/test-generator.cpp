#include <iostream>
#include <set>
#include <vector>
#include <fstream>
#include <cstdlib>
#include <ctime>

using namespace std;

void generate_test_cases(int MAX_SZ, bool include_unite, bool include_build_sorted, string filename = "input.txt"){
    // cout<<"Generating testcase with MAX_SZ = "<<MAX_SZ<<", include_unite = "<<include_unite<<", include_build_sorted = "<<include_build_sorted<<endl;   
    cout<<"\nGenerating testcase: "<<filename<<endl;
    int MX_VAL = 2*MAX_SZ;
    ofstream out(filename);
    if(!out){
        cerr << "Error opening file: " << filename << endl;
        return;
    }   
    set<int> inserted_elements;
    set<int> priorities;
    vector<pair<int,int>> elements;
    auto insert_element = [&](){
        if(inserted_elements.size() == MAX_SZ) return;
        int key = rand() % MX_VAL;
        while(inserted_elements.count(key)){
            key = rand() % MX_VAL;
        }
        int pr = rand() % MX_VAL;
        while(priorities.count(pr)){
            pr = rand() % MX_VAL;
        }
        inserted_elements.insert(key);
        priorities.insert(pr);
        elements.push_back({key, pr});
        out << "INSERT " << key << ' ' << pr << '\n';
    };
    auto erase_element = [&](){
        if(inserted_elements.size() == 0) return;
        int idx = rand() % elements.size();
        int key = elements[idx].first;
        inserted_elements.erase(key);
        priorities.erase(elements[idx].second);
        elements.erase(elements.begin() + idx);
        out << "ERASE " << key << '\n';
    };
    auto search_element = [&](){
        int find = rand() % 2;
        int key = rand() % MX_VAL;
        if(find && inserted_elements.size() > 0){
            int idx = rand() % elements.size();
            key = elements[idx].first;
        }
        out << "SEARCH " << key << '\n';
    };
    auto new_treap = [&](){
        out << "NEW\n";
    };
    auto unite_treap = [&](){
        out << "UNITE\n";
    };
    auto display_treap = [&](){
        out << "DISPLAY\n";
    };
    auto is_treap = [&](){
        out << "IS_TREAP?\n";
    };
    auto build_sorted = [&](int size){
        inserted_elements.clear();
        priorities.clear();
        elements.clear();
        out << "BUILD_SORTED " << size << '\n';
        vector<int> keys, prios;
        keys.push_back(rand()%100);
        prios.push_back(rand()%100);
        for(int i = 0; i < size; i++){
            keys.push_back(keys.back() + 1 + rand()%3);
            prios.push_back(prios.back() + 1 + rand()%3);
            inserted_elements.insert(keys.back());
            priorities.insert(prios.back());
            elements.push_back({keys.back(), prios.back()});
        }
        reverse(keys.begin(), keys.end());
        reverse(prios.begin(), prios.end());
        for(int i = 0; i < size; i++) out << keys[i] << ' ';
        out << '\n';
        for(int i = 0; i < size; i++) out << prios[i] << ' ';
        out << '\n';
    };
    if(include_unite){
        int num_treaps = 2 + rand()%5;
        for(int i = 0; i < num_treaps; i++){
            new_treap();
            int sz = (rand())%(MAX_SZ/num_treaps) + 1;
            for(int j = 0; j < sz; j++) insert_element();
            if(inserted_elements.size() <= 40) display_treap();
        }
        unite_treap();
    }
    else if(include_build_sorted){
        new_treap();
        build_sorted(MAX_SZ);
        for(int i = 0; i < min(MAX_SZ,1000); i++){
            int op = rand()%10;
            if(op == 0) insert_element();
            else if(op <= 6) erase_element();
            else search_element();
        }
    }
    else{
        new_treap();
        int initial_size = MAX_SZ/4;
        for(int i = 0; i < initial_size; i++) insert_element();
        if(inserted_elements.size() <= 40) display_treap();
        int operations = MAX_SZ;
        for(int i = 0; i < operations; i++){
            int op = rand()%3;
            if(op == 0) insert_element();
            else if(op == 1) erase_element();
            else search_element();
        }
    }
    is_treap();
    if(inserted_elements.size()<=40){
        display_treap();
    }
    out << "QUIT\n";
}

int main(int argc, char* argv[]){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    srand(213);
    int file_num = 1;
    bool overWriteOutput = true;

    auto inputFile = [&](){
        string directory =  "tests/test" + to_string(file_num);
        string file = directory + "/input.txt";
        system(("mkdir -p " + directory).c_str());
        return file;
    };
    auto outputFile = [&](){
        if(!overWriteOutput){
            file_num++;
            overWriteOutput = true;
        }
        string directory =  "tests/test" + to_string(file_num++);
        string file = directory + "/output.txt";
        system(("mkdir -p " + directory).c_str());
        return file;
    };
    auto runTest = [&](){
        string infile = inputFile();
        string outfile = outputFile();
        string command = "./treap < " + infile + " > " + outfile;
        // cout<<"Running command: "<<command<<endl;
        system(command.c_str());
    };
    
    //insert, search, erase
    generate_test_cases(7, false, false, inputFile());
    runTest();
    generate_test_cases(15, false, false, inputFile());
    runTest();
    generate_test_cases(20, false, false, inputFile());
    runTest();
    generate_test_cases(40, false, false, inputFile());
    runTest();
    generate_test_cases(100, false, false, inputFile());
    runTest();
    
    //insert, search, erase big
    generate_test_cases(1000, false, false, inputFile());
    runTest();
    generate_test_cases(10000, false, false, inputFile());
    runTest();
    generate_test_cases(100000, false, false, inputFile());
    runTest();
    
    //unite
    generate_test_cases(20, true, false, inputFile());
    runTest();
    generate_test_cases(50, true, false, inputFile());
    runTest();
    generate_test_cases(100, true, false, inputFile());
    runTest();

    //unite big
    generate_test_cases(10000, true, false, inputFile());
    runTest();

    //build sorted
    generate_test_cases(10, false, true, inputFile());
    runTest();
    generate_test_cases(100, false, true, inputFile());
    runTest();
    generate_test_cases(1000, false, true, inputFile());
    runTest();
    generate_test_cases(100000, false, true, inputFile());
    runTest();

    return 0;
}