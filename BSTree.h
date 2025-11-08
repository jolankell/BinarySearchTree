////
// Description: This class is a template class inheriting from the 
// BSTInterface abstract class. This class is a binary search tree
// with a BinaryNode class to hold to data the data being held in 
// the list. The tree has a number of functions available for use,
// for inserting things into the tree, deleting, finding things 
// in the tree, printing the tree, etc.
////

#include "BSTInterface.h"
#include <string>

using namespace std;

template <typename KeyComparable, typename Value >
class BinarySearchTree : BSTInterface < KeyComparable, Value >  {
  private:	

	/*
	* Private BinaryNode Class 
	*/
	class BinaryNode {
		public:
			KeyComparable key;
			Value value;

			BinaryNode *left;
			BinaryNode *right;
			//Initialize class members from constructor arguments 
			//by using a member initializer list.
			//This method uses direct initialization, which is more
			//efficient than using assignment operators inside the constructor body.
			BinaryNode( KeyComparable & key, Value & value, BinaryNode *left = nullptr, BinaryNode *right = nullptr)
				: value{ value }, left{ left }, right{ right } , key{ key }
			{

			}

	};	// end of BinaryNode class

	// the root node of the tree
	BinaryNode *root = nullptr;

	/*
	* Inserts a node into the tree
	* returns true if item inserted
	* returns false if item not inserted (Key already in tree)
	* maintains this property of the tree:
	*     All nodes to the left will be less
	*     All nodes to the right will be greater	
	*/
	bool insert(Value item, KeyComparable key, BinaryNode * node) {
		BinaryNode* currentVal = root;
		bool done = false;
		if (currentVal == nullptr) {
			root = new BinaryNode(key, item);
			return true;
		}
		else {
			while (done == false) {
				if (key > currentVal->key) {
					if (currentVal->right == nullptr) {
						currentVal->right = new BinaryNode(key, item);
						done = true;
					}
					else {
						currentVal = currentVal->right;
						continue;
					}
				}
				else if (key < currentVal->key) {
					if (currentVal->left == nullptr) {
						currentVal->left = new BinaryNode(key, item);
						done = true;
					}
					else {
						currentVal = currentVal->left;
						continue;
					}
				}
				else {
					return false;
				}
			}
			if (done == true) {
				return true;
			}
		}
		return false;		
	}

	/*
	* remove a node from the tree
	* maintains this property of th tree:
	*     All nodes to the left will be less
	*     All nodes to the right will be greater
	*/
	void remove(const KeyComparable & key, BinaryNode *& t) {
		BinaryNode* trash = nullptr;
		BinaryNode* temp = t;
		if (key == root->key) {	//case to remove the root
			trash = temp;
			temp = temp->left;	//moves temp to trash->left
			if (temp == nullptr) {//if nothing is left of the trash
				root = root->right;
				delete trash;
			}
			else if (temp->right == nullptr) {	//if nothing to the right
				temp->right = root->right;
				root = temp;
				temp = nullptr;
				delete trash;
			}
			else {//if trash->left is not null and trash->left->right is not null
				while (temp->right->right != nullptr) {//goes until last item is t->right
					temp = temp->right;
				}
				temp->right->left = root->left;
				temp->right->right = root->right;
				root = temp->right;
				temp->right = nullptr;
				delete trash;
			}
		}
		else {	//case for anything other than the root
			if (find(key, root) != nullptr) {//check if thing to remove is in the tree
				while (temp->key != key) {	//loop to get trash on the item to remove
					if (key > temp->key) {	//and temp on the item before it
						if (temp->right->key == key) {
							trash = temp->right;
							break;
						}
						temp = temp->right; continue;
					}
					else if (key < temp->key) {
						if (temp->left->key == key) {
							trash = temp->left;
							break;
						}
						temp = temp->left; continue;
					}
				}

				if (trash->left == nullptr && trash->right != nullptr) {
				//if nothing left of trash and something right of trash
					if (key > temp->key) {
					//checks which direction we came from to get to trash
						temp->right = trash->right;
						delete trash;
					}
					else /*(key < t->key)*/ {
						temp->left = trash->right;
						delete trash;
					}
				}
				else if (trash->right == nullptr && trash->left != nullptr) {
				//if nothing right of trash and something left of trash
					if (key > temp->key) {
					//checks which direction we came from to get to trash
						temp->right = trash->left;
						delete trash;
					}
					else /*(key < t->key)*/ {
						temp->left = trash->left;
						delete trash;
					}
				}
				else if (trash->right != nullptr && trash->left != nullptr) {
					//if something is both left and right of trash
					BinaryNode* temp2 = trash->left;
	
					if (temp2->right == nullptr) {
					//if trash->left->right is null
						temp2->right = trash->right;
						if (key > temp->key) {
						//checks which direction we came from to get to trash
							temp->right = temp2;
						}
						else /*(key < t->key)*/ {
							temp->left = temp2;
						}
						delete trash;
					}
					else {//if trash->left->right is not null
						while (temp2->right->right != nullptr) {	//goes until last item is temp2->right
							temp2 = temp2->right;
						}
						if (key > temp->key) {
							//checks which direction we came from to get to trash
							temp->right = temp2->right;
						}
						else /*(key < temp->key)*/ {
							temp->left = temp2->right;
						}
						
						if (temp2->right->left != nullptr) {
							temp2->right = temp2->right->left;
							if (key > temp->key) {
								//checks which direction we came from to get to trash
								temp->right->left = trash->left;
								temp->right->right = trash->right;
								delete trash;
							}
							else /*(key < temp->key)*/ {
								temp->left->left = trash->left;
								temp->left->right = trash->right;
								delete trash;
							}
						}
						else {
							temp2->right = nullptr;
							if (key > temp->key) {
								//checks which direction we came from to get to trash
								temp->right->left = trash->left;
								temp->right->right = trash->right;
								delete trash;
							}
							else /*(key < temp->key)*/ {
								temp->left->left = trash->left;
								temp->left->right = trash->right;
								delete trash;
							}
						}
					}
				}
				else {//if both left and right of trash are null
					if (key > temp->key) {
					//checks which direction we came from to get to trash
						temp->right = nullptr;
						delete trash;
					}
					else /*(key < t->key)*/ {
						temp->left = nullptr;
						delete trash;
					}
				}
			}
		}
	}

	/*
	* Finds the node with the smallest element in the subtree
	*/
	BinaryNode * findMin(BinaryNode *t) const {
		if (t == nullptr) {
			return t;
		}
		else {
			while (t->left != nullptr) {
				t = t->left;
			}
			if (t->left == nullptr) {
				return t;
			}
		}
		return nullptr;
	}

	/*
	* Finds the node with the largest element in the subtree
	*/
	BinaryNode * findMax(BinaryNode *t) const {
		if (t == nullptr) {
			return t;
		}
		else {
			while (t->right != nullptr) {
				t = t->right;
			}
			if (t->right == nullptr) {
				return t;
			}	
		}
		return nullptr;
	}

	/*
	* Finds the node with that satisfies equality for the element
	*/
	BinaryNode *  find(const KeyComparable & key, BinaryNode *node) const {
		if (node == nullptr) {		//node starts at root
			return nullptr;
		}
		else {
			while (node->key != key) {
				if (key > node->key) {
					if (node->right == nullptr) {
						return nullptr;
					}
					node = node->right;
					continue;
				}
				else if (key < node->key) {
					if (node->left == nullptr) {
						return nullptr;
					}
					node = node->left;
					continue;
				}
			}
			if (node->key == key) {
				return node;
			}
			else {
				return nullptr;
			}
		}	
	}

	/*
	* Returns true if the item is found in the tree
	*/
	bool contains(const Value & item, BinaryNode *t) const {
		// optional code
	}

	/*
	* Removes all elelements from the tree
	*/
	void makeEmpty(BinaryNode * & t) {
		// optional code
	}

	/*
	* Prints all the data from the tree in order based on key
	*/
	void printTree(BinaryNode *t, std::ostream & out) const {
		if (t->left != nullptr) {
			printTree(t->left, out);
		}
		
		out << *t->value << endl;
		
		if (t->right != nullptr) {
				printTree(t->right, out);
		}

	}
	
 public:
	BinarySearchTree() {
		// optional code
	}
	
	~BinarySearchTree() {
		// optional code
	}

	/*
	* Finds the node with the smallest element in the tree
	*/
	const Value findMin() const {
		if (findMin(root) != nullptr) {
			BinaryNode* temp;
			temp = findMin(root);
			return temp->value;
		}
		else {
			return nullptr;
		}
	}

	/*
	* Finds the node with the largest element in the tree
	*/
	const Value findMax() const {
		if (findMax(root) != nullptr) {
			BinaryNode* temp;
			temp = findMax(root);
			return temp->value;
		}
		else {
			return nullptr;
		}
	}

	/*
	* Finds the node with that the key
	* updates the founditem refrerence if found
	* returns true if it was found 
	* returns false if it was not 
	*/
	bool find(const KeyComparable & key , Value & founditem) const {
		BinaryNode* temp;
		if (find(key, root) != nullptr) {
			temp = find(key, root);
			founditem = temp->value;
			return true;
		}
		else {
			return false;
		}
	}

	/*
	* Returns true if the item is found in the tree
	*/
	bool contains(const KeyComparable & key) const {
		// optional code
		return false;
	}

	/*
	* Returns true if tree has no nodes
	*/
	bool isEmpty() const{
		// optional code
		return root == nullptr;
	}

	/*
	* Prints all the data from the tree in order based on key
	*/
	void printTree(std::ostream & out = cout) const {
		// TODO Calls the private printTree function
		printTree(root , out);
	}

	/*
	* Removes all nodes from the tree	
	*/
	void makeEmpty() {
		// optional code 
	}

	/*
	* Inserts a node into the tree
	* maintains this property of the tree:
	*     All nodes to the left will be less
	*     All nodes to the right will be greater
	*/
	bool insert( Value value,  KeyComparable key) {
		if (insert(value, key, root) == true) {
			return true;
		}
		else {
			return false;
		}
	}

	/*
	* Removes the nodes if it contains the given item
	*/
	void remove(const KeyComparable & key) {
		remove(key, root);
	}

};  // end of BinarySearchTree class