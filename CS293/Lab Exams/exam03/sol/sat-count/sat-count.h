// DO NOT MODIFY THIS FILE

#ifndef SAT_COUNT_H
#define SAT_COUNT_H

#include <vector>
#include <map>
#include <set>
#include <string>
#include <cassert>

using namespace std;

struct OBDD {
  int id;
  const string variable;
  OBDD* left;
  OBDD* right;
  OBDD(int id_, string var, OBDD* lc, OBDD* rc) : id(id_), variable(var), left(lc), right(rc) {}
};

void printDOT(OBDD* root); // Prints OBDD to "tree.dot"
                           // To view $xdot tree.dot

//implement this function
long long sat_count(OBDD* root);

#endif
