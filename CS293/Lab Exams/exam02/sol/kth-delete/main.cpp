#include "bst.h"
#include <iostream>
#include <vector>
#include <unordered_map>
#include <fstream>
//No need to change anything here

using namespace std;

int emitDOT(Node* u, ostream& out, unordered_map<Node*, int>& id, int& nxt) {
    if (!u) return -1;
    int my = id.emplace(u, nxt).first->second;
    if (my == nxt) {
        out << "  n" << my << " [label=\"" << u->data << "\"];\n";
        ++nxt;
    }
    int L = emitDOT(u->left, out, id, nxt);
    int R = emitDOT(u->right, out, id, nxt);
    if (L != -1) out << "  n" << my << " -> n" << L << " [label=\"L\"];\n";
    if (R != -1) out << "  n" << my << " -> n" << R << " [label=\"R\"];\n";
    return my;
}

void printDOT(Node* root, ostream& out = cout) {
    out << "digraph G {\n  node [shape=circle];\n";
    unordered_map<Node*, int> id; int nxt = 0;
    emitDOT(root, out, id, nxt);
    out << "}\n";
}

vector<string> parse;
void split (string str, char seperator) {
    parse.clear();
    unsigned i = 0;
    int startIndex = 0, endIndex = 0;
    while ( i <= str.length() ) {
      if (str[i] == seperator || i == str.length()) {
        endIndex = i;
        parse.push_back(str.substr(startIndex,endIndex-startIndex));
        startIndex = endIndex + 1;
      }
      i++;
    }
}

int main(int argc, char **argv) {

  char which = '1';
  if( argc >= 2 ) {
    if( argv[1][0] == '0' ) {
      cout << "Entering in the interactive mode:\n";
      which = '0';
    }else if (freopen(argv[1], "r", stdin) == nullptr) {
      std::cerr << "Error: Could not open input file " << argv[1] << std::endl;
      cout<<"Give mode of operation:\n 0 for interactive testing \n"
        "<file> for feeding testcases via file \n"
        " no options for testing findlca \n" << endl;
      return 1;
    }
  }
  Node* root = NULL;

  if (which == '1') {
    int kSmall;
    std::cin >> kSmall; // k for smallest
    int kLarge;
    std::cin >> kLarge; // k for largest
    std::vector<int> bstValues;
    int value;
    while (std::cin>>value) {
        bstValues.push_back(value);
    }

    root = createBST(bstValues);

    findAndDeleteKth(root, kSmall, kLarge);
    inorder(root);
    std::cout << std::endl;

    return 0;
  }else if( which == '0') {
    string s;
    while(true){
      cout<<">>>"; getline(cin,s); split(s,' ');
      if(parse[0]=="LOAD") {
        ifstream f{parse[1]};
        std::vector<int> bstValues;
        int value;
        while (f>>value) {
          bstValues.push_back(value);
        }
        root = createBST(bstValues);
      }else if(parse[0]=="DELETE"){
        int kSmall = stoi(parse[1]);
        int kLarge = stoi(parse[2]);
        findAndDeleteKth(root, kSmall, kLarge);
      }else if(parse[0]=="DUMP"){
        ofstream f("tree.dot");
        printDOT( root, f);
        f.close();
        cout << "Dumped the tree in tree.dot" << endl;
      }else if(parse[0]=="QUIT"){
        break;
      }else{
        cout<<parse[0] << " is an INVALID REQUEST"<<endl;
      }
    }
  }
}
