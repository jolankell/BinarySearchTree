////
// Name: Nolan Kelly
// Program Name: Lab 1 BST - node based
//
// Description: This program reads in some information on computer scientists
// from a file including name, ID, ect. and then will sort the scientists based
// on their ID value in a binary search tree. Then we perform a couple actions 
// with the data stored in trees, we remove all the scientists with odd numbered 
// ID values, search for certain ID values and the biggest ID value, and the remove
// certain ID values, all outcomes are outputted to the screen.
////

#include "BSTree.h"
#include "ComputerScientist.h"
#include <string>
#include <fstream>
#include <vector>
#include <algorithm>
#include <random>
#include <string>
#include <sstream>


// Helper funcion to break the argument string into parts by the delimiter
vector<string> split(const string& s, char delim) {
	stringstream ss(s);
	string item;
	vector<string> tokens;
	while (getline(ss, item, delim)) {
		tokens.push_back(item);
	}
	return tokens;
}

// Helper function to Read in the CStist info and puts it into vector of CStist* and then shuffled thier order
vector<ComputerScientist*> load(const string& filename) {
	vector<ComputerScientist*> list;
	std::ifstream file(filename);

	std::string str;
	while (std::getline(file, str)) {
		vector<string> tokens = split(str, ',');

		list.push_back(new ComputerScientist(tokens[1], tokens[2], tokens[3], stoi(tokens[0])));
	}

	auto rng = default_random_engine{};
	//I wonder why I need this?
	std::shuffle(std::begin(list), std::end(list), rng);
	return list;
}

int main() {
	// Uncomment later to try the different files out
	//vector<ComputerScientist*> list = load("csListSmall.txt");
	vector<ComputerScientist*> list = load("csListMed.txt"); // use this file for turn-in
	//vector<ComputerScientist*> list = load("csList.txt");

	BinarySearchTree<int, ComputerScientist*> tree1;

	for (int i = 0; i < list.size(); i++) {
		//cout << *list[i] << endl;					// remove later;  temporarily inserted to prove there is data
		tree1.insert(list[i], list[i]->getID());
	}
	cout << "Tree 1: " << endl;
	tree1.printTree();
	cout << endl << endl;

	//variable set up for odd ID removal below

	int a, b = 0; ComputerScientist* x;
	x = tree1.findMin(); 
	a = x->getID();	//a = min ID value in tree
	x = tree1.findMax();
	b = x->getID();	//b = max ID value in tree
	if (a % 2 == 0) {
		a += 1;
	}
	for (int c = a; c <= b; c += 2) {
		tree1.remove(c);
	}

	cout << "Tree 1 After odd removals: " << endl;
	tree1.printTree();
	cout << endl << endl;



	BinarySearchTree<int, ComputerScientist*> tree2;
	tree2.insert(new ComputerScientist("Robert", "Ward", "Education", 50), 50);
	tree2.insert(new ComputerScientist("Grace", "Hopper", "Compilers", 40), 40);
	tree2.insert(new ComputerScientist("Alan", "Turing", "Cryptogarphy", 60), 60);
	tree2.insert(new ComputerScientist("John", "von Neumann", "Hardware", 45), 45);
	tree2.insert(new ComputerScientist("Dennis", "Ritchie", "Compilers", 55), 55);
	tree2.insert(new ComputerScientist("Ada", "Lovelace", "Programming", 30), 30);
	tree2.insert(new ComputerScientist("Edsger", "Dikstra", "Algorithms", 80), 80);
	tree2.insert(new ComputerScientist("Ken", "Thompson", "OS", 70), 70);
	tree2.insert(new ComputerScientist("Lonnie", "Heinke", "Game AI", 43), 43);
	tree2.insert(new ComputerScientist("Thing", "One", "SkyNet", 47), 47);
	tree2.insert(new ComputerScientist("Thing", "Two", "Holo Deck", 48), 48);

	cout << "Tree 2 After insertions: " << endl;
	tree2.printTree();
	cout << endl << endl;

	cout << "Tree 2 Testing find and findMax : " << endl;
	cout << "Searching for ID 80: ";
	ComputerScientist* find;
	if (tree2.find(80, find)) {
		cout << *find << endl;
	}
	else {
		cout << "Not Found" << endl;
	}

	find = tree2.findMax();
	if (find != nullptr) {
		cout << "FindMax: " << *find << endl << endl;
	}
	else {
		cout << "FindMax: returned a nullptr \n\n";
	}

	tree2.remove(80);
	tree2.remove(50);
	tree2.remove(30);
	tree2.remove(40);

	cout << "Tree 2 After deletions: " << endl;
	tree2.printTree();

	system("pause");
	return 0;
}