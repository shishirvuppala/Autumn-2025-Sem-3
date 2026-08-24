// DO NOT MODIFY THIS FILE

#include "sat-count.h"
#include <iostream>
#include <vector>
#include <set>
#include <unordered_map>
#include <fstream>
//No need to change anything here

using namespace std;


int main(int argc, char **argv) {

  if (argc > 1) {
    if (freopen(argv[1], "r", stdin) == nullptr) // cin redirects to file argv[1]
      {
        std::cerr << "Error: Could not open input file " << argv[1] << std::endl;
        return 1;
      }
  }


    unsigned n; std::cin >> n; // Number of internal nodes

    unordered_map<int, OBDD*> obdd_map;

    obdd_map[0] = new OBDD(0,"T",NULL, NULL ); // True leaf
    obdd_map[-1] = new OBDD(-1,"F",NULL, NULL ); //False leaf

    OBDD* root = NULL;
    for( unsigned i = 0; i < n; i++) {
      int id;
      std::string var;
      int falseChild;
      int trueChild;
      std::cin >> id >> var >> falseChild >> trueChild;
      OBDD* fc  = obdd_map[falseChild];
      OBDD* tc  = obdd_map[trueChild];
      root = new OBDD(id,var,fc,tc);
      obdd_map[id] = root;
    }
    assert(root);

    // std::cout << "# sat-count:"<< sat_count(root) << std::endl;

    std::cout << sat_count(root) << std::endl;

    return 0;
}
