/* ASSUMPTIONS:
1. When a node must be split and has an odd number of keys, the extra key will go to the new right-hand node.
2. There will never be a duplicate key passed to insert.
*/

//includes
#include <vector>
#include <algorithm>
#include <fstream>
#include <iostream>

#ifndef DS_BPLUSTREE
#define DS_BPLUSTREE

///////////////////////////////////////////////////////////////////////////////
//DO NOT CHANGE THIS CODE
///////////////////////////////////////////////////////////////////////////////

//Do not implement the class here, this is a forward declaration. Implement at
//the bottom of the .h file
template <class T> class BPlusTree; 

template <class T>
class BPlusTreeNode{
public:
	BPlusTreeNode() : parent(NULL) {};
	bool is_leaf();
	bool contains(const T& key);

	//For grading only. This is bad practice to have, because
	//it exposes a private member variable.
	BPlusTreeNode* get_parent() { return parent; } 

	//We need this to let BPlusTree access private members
	friend class BPlusTree<T>; 
private:
	bool contains(const T& key,std::size_t low,std::size_t high);
	std::vector<T> keys;
	std::vector<BPlusTreeNode*> children;
	BPlusTreeNode* parent;
};

template <class T>
bool BPlusTreeNode<T>::is_leaf(){
	for(unsigned int i=0; i<children.size(); i++){
		if(children[i]){
			return false;
		}
	}
	return true;
}

template <class T>
bool BPlusTreeNode<T>::contains(const T& key){
	return contains(key,0,keys.size()-1);
}

//Private method takes advantage of the fact keys are sorted
template <class T>
bool BPlusTreeNode<T>::contains(const T& key,std::size_t low,std::size_t high){
	if(low>high){
		return false;
	}
	if(low==high){
		return key == keys[low];
	}
	std::size_t mid = (low+high)/2;
	if(key<=keys[mid]){
		return contains(key,0,mid);
	}
	else{
		return contains(key,mid+1,high);
	}
}

///////////////////////////////////////////////////////////////////////////////////////
//Your BPlusTree implementation goes below this point.
///////////////////////////////////////////////////////////////////////////////////////

//main class
template <class T>
class BPlusTree{
	public:

		//initializer
		BPlusTree(unsigned int x) {
			maxDegree = x < 3 ? 3 : x;
		}

		//copy
		BPlusTree (const BPlusTree<T>& oldTree) {
			maxDegree = oldTree.maxDegree;
			levels = oldTree.levels;
			destroyTree(head);
			copyTree(head, oldTree.head);
		}

		//= operarator
		BPlusTree<T>& operator= (const BPlusTree<T>& oldTree) {
            if (this != &oldTree) {
                BPlusTreeNode<T>* replacement = NULL;
                copyTree(replacement, oldTree.head);
                destroyTree(head);
                head = replacement;
                maxDegree = oldTree.maxDegree;
                levels = oldTree.levels;
            }
            return *this;
        }

		//destructor
		~BPlusTree() {
			destroyTree(head);
		}

		//funcitons
		void insert(T insertion);
		BPlusTreeNode<T>* find(T finding);
		void copyTree(BPlusTreeNode<T>* &currentNode, BPlusTreeNode<T>* old);
		void destroyTree(BPlusTreeNode<T>* head);

		//print helpers
		void print_sideways_again(std::ofstream &out, 
		BPlusTreeNode<T>* node, unsigned int level);
		void print_BFS_again(std::ofstream &out, BPlusTreeNode<T>* node);

		//prints
		void print_sideways(std::ofstream &out) {
			
			if (head == NULL) {
				out << "Tree is empty.\n";
			}
			else if (head->keys.size() == 0) {
				out << "Tree is empty.\n";
			}
			else {
				print_sideways_again(out, head, 0);
			}
		}
		void print_BFS(std::ofstream &out) {
			if (head == NULL) {
				out << "Tree is empty.\n";
			}
			else if (head->keys.size() == 0) {
				out << "Tree is empty.\n";
			}
			else {
				print_BFS_again(out, head);
			}
		}
		void print_BFS_pretty(std::ofstream &out) {

		}
		

	private:

		//ints
		unsigned int maxDegree;
		unsigned int levels = 0;
		BPlusTreeNode<T>* head = new BPlusTreeNode<T>();



		
};

//sideways helper
template <class T>
void BPlusTree<T>::print_sideways_again(std::ofstream &out, 
BPlusTreeNode<T>* node, unsigned int level) {
	
	//if it has children
	if (node->children.size() != 0) {

		//repeat with first hald
		for (unsigned int x = 0; x < node->children.size()/2; x++) {
			print_sideways_again(out, node->children[x], level + 1);
		}

		//output tab
		for (unsigned int x = 0; x < level; x++) {
			out << "\t";
		}

		//print first node key
		out << node->keys[0];

		//if there are more in the node repear with ,
		if (node->keys.size() > 1) {
			for (unsigned int x = 1; x < node->keys.size(); x++) {
				out << "," << node->keys[x];
			}
		}

		//print first node key
		out << std::endl;

		//if there are more in the node repear with ,
		for (unsigned int x = node->children.size()/2; x < node->children.size(); x++) {
			print_sideways_again(out, node->children[x], level + 1);
		}
	}
	else {

		//output tab
		for (unsigned int x = 0; x < level; x++) {
			out << "\t";
		}

		//print first node key
		out << node->keys[0];

		//if there are more in the node repear with ,
		if (node->keys.size() > 1) {
			for (unsigned int x = 1; x < node->keys.size(); x++) {
				out << "," << node->keys[x];
			}
		}

		//final line
		out << std::endl;
	}
}

//BFS helper
template <class T>
void BPlusTree<T>::print_BFS_again(std::ofstream &out, BPlusTreeNode<T>* node) {
	
	//temp vectors
	std::vector<BPlusTreeNode<T>*> print;
	std::vector<BPlusTreeNode<T>*> later;

	//pushback the first node
	print.push_back(node);

	//while it is running
	while (print.size() > 0) {

		//for each in print
		for (unsigned int x = 0; x < print.size(); x++) {

			//push its children to later
			for (unsigned int y = 0; y < print[x]->children.size(); y++) {
				later.push_back(print[x]->children[y]);
			}
		}

		//for each in print
		for (unsigned int x = 0; x < print.size(); x++) {
			
			for (unsigned int y = 0; y < print[x]->keys.size(); y++) {
			}

			//if it is the first time through
			if (x == 0) {



				//put out the first
				out << print[x]->keys[0];

				if (print[x]->keys.size() > 1) {
					for (unsigned int y = 1; y < print[x]->keys.size(); y++) {
						out << "," << print[x]->keys[y];
					}
				}
			}

			//if it isnt the first time
			else {

				//add a tab and print the first key
				out << "\t";
				out << print[x]->keys[0];

				//combine with ,
				if (print[x]->keys.size() > 1) {
					for (unsigned int y = 1; y < print[x]->keys.size(); y++) {
						out << "," << print[x]->keys[y];
					}
				}

			}
		}

		//final line
		out << std::endl;

		//set print to later and clear later
		print = later;
		later.clear();
	}
}

//copy tree
template <class T>
void BPlusTree<T>::copyTree(BPlusTreeNode<T>* &currentCopy, BPlusTreeNode<T>* old) {

	currentCopy = new BPlusTreeNode<T>;
    currentCopy->keys = old->keys;
    for (unsigned int x = 0; x < old->children.size(); x++) {
        BPlusTreeNode<T>* newNode = NULL;
        copyTree(newNode, old->children[x]);
        newNode->parent = currentCopy;
        currentCopy->children.push_back(newNode);
    }

}

//destroy tree
template <class T>
void BPlusTree<T>::destroyTree(BPlusTreeNode<T>* node) {

	//if the node is NULL
	if (node == NULL) {
		return;
	}

	//if there are children
	if (node->children.size() > 0) {

		//repeat with child
		for (unsigned int x = 0; x < node->children.size(); x++) {
			destroyTree(node->children[x]);
		}
	}

	//delete 
	delete node;
}


//insertion
template <class T>
void BPlusTree<T>::insert(T insertion){

	//if head doesnt exist
	if (head->keys.size() == 0) {

		//push back the keys
		head->keys.push_back(insertion);

	}
	else {
		
		//get a currentNode
		BPlusTreeNode<T>* currentNode = head;

		//find
		currentNode = find(insertion);

		unsigned int loc = 0;

		//gets where loc needs to be
		for (; loc < currentNode->keys.size() && 
		currentNode->keys[0] >= currentNode->keys[loc]; loc++) {} 

		//inserts the insertion into the leaf node
		currentNode->keys.insert(currentNode->keys.begin() + loc, insertion);

		//sort the keys
		std::sort(currentNode->keys.begin(), currentNode->keys.end());

		//check if it needs to split
		while (currentNode->keys.size() >= maxDegree) {
			//get the split location
			int middle = maxDegree/2;

			//I NAME THIS MIDDLE CHILD BECAUSE THATS MY SISTER
			int maggie = middle + 1;

			//create the new section
			BPlusTreeNode<T>* leftNode = new BPlusTreeNode<T>();
			BPlusTreeNode<T>* rightNode = new BPlusTreeNode<T>();

			//makes empty
			leftNode->keys.clear();
			rightNode->keys.clear();
			leftNode->children.clear();
			rightNode->children.clear();

			//create 2 new vectors for currentNode and new's keys
			if (currentNode->children.size() != 0) {
				rightNode->keys = std::vector<T>(currentNode->keys.begin()+middle+1, 
				currentNode->keys.end()); 
			}
			else {
				rightNode->keys = std::vector<T>(currentNode->keys.begin()+middle, 
				currentNode->keys.end());
			}
			leftNode->keys = std::vector<T>(currentNode->keys.begin(), 
			currentNode->keys.begin()+middle);
			
			
			//if currentNode is root
			if (!currentNode->parent) {

				//set the parents to currentNode
				leftNode->parent = currentNode;
				rightNode->parent = currentNode;

				//if currentNode has a child
				if (currentNode->children.size() != 0) {
					
					//set the children
					rightNode->children = std::vector<BPlusTreeNode<T>*>
					(currentNode->children.begin()+maggie, 
					currentNode->children.end());
					leftNode->children = std::vector<BPlusTreeNode<T>*>
					(currentNode->children.begin(), 
					currentNode->children.begin()+maggie);

					//set the children's parent
					for (unsigned int x = 0; x < rightNode->children.size(); x++) {
						rightNode->children[x]->parent = rightNode;
					}
					for (unsigned int x = 0; x < leftNode->children.size(); x++) {
						leftNode->children[x]->parent = leftNode;
					}

				}

				//clear children and push back new children 
				currentNode->children.clear();
				currentNode->children.push_back(leftNode);
				currentNode->children.push_back(rightNode);

				//reset the keys to temp
				T temp = currentNode->keys[middle];
				currentNode->keys.clear();
				currentNode->keys.push_back(temp);


			}

			//if not root
			else {

				//get a location variable
				unsigned int loc = 0;

				//gets where loc needs to be
				for (; currentNode->parent->children[loc] != currentNode; loc++) {} 

				//erase current nodes from the parent
				currentNode->parent->children.erase(currentNode->parent->children.begin() + loc);

				//resets the parents
				leftNode->parent = currentNode->parent;
				rightNode->parent = currentNode->parent;
				

				//has child
				if (currentNode->children.size() != 0) {
					
					//set the children
					rightNode->children = std::vector<BPlusTreeNode<T>*>
					(currentNode->children.begin()+maggie, 
					currentNode->children.end());
					leftNode->children = std::vector<BPlusTreeNode<T>*>
					(currentNode->children.begin(), 
					currentNode->children.begin()+maggie);

                    for (unsigned int x = 0; x < rightNode->children.size(); x++) {
                        rightNode->children[x]->parent = rightNode;
                    }
                    for (unsigned int x = 0; x < leftNode->children.size(); x++) {
                        leftNode->children[x]->parent = leftNode;
                    }
				}

				//insert into the currentNode
				currentNode->parent->children
				.insert(currentNode->parent->children.begin() + loc, rightNode);
				currentNode->parent->children
				.insert(currentNode->parent->children.begin() + loc, leftNode);
				currentNode->parent->keys
				.insert(currentNode->parent->keys.begin() + loc, currentNode->keys[middle]);
				
				//get to delete
				BPlusTreeNode<T>* toDel = currentNode;
				currentNode = currentNode->parent;
				
				//delete
				delete toDel;
			}

		}
	}


	return;
 }

//find
template <class T>
BPlusTreeNode<T>* BPlusTree<T>::find(T key) {

	//if head doesnt exist
	if (head == NULL) {
		return NULL;
	}

	//if it is an empty tree, return null
	if (head->keys.empty()) {
		return NULL;
	}

	//create a currentFind node
	BPlusTreeNode<T>* currentFind = head;

	//while it isnt the end
	while (!currentFind->is_leaf()) {

		//while x is inside of keys
		for (unsigned int x = 0; x < currentFind->keys.size(); x++) {

			//if the number is less than to the current key, set the currentFind
			 if (currentFind->keys[x] > key) {
				currentFind = currentFind->children[x];
				break;
			 }

			 //if x is the last in the list
			 if (x == currentFind->keys.size() - 1) {
				currentFind = currentFind->children[x+1];
				break;
			 }
		}
		
	}

	//return
	return currentFind;

}

#endif
