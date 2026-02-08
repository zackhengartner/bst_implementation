//==============================================================================================
// BST.cpp
//
// This class implements nodes to create a binary search tree with all kinds of functionality 
// including insert, remove, search, next, prev, parent, child, min, max, list, and clear.
//
// Author:    Zackery Hengartner
// Date:      6/1/2025

#include "BST.h"
#include <iostream>
#include <string>


BST::BST()
{
     // constructor -- there's really nothing to do here; we just
     // have to make sure the list pointer starts at NULL.  That
     // default value is in the header anyway, but we'll (redundantly)
     // initialize it here, just for clarity (and to be sure!)
     //
     root = NULL; // When we construct a "new" list, there IS NO first node!
}

BST::~BST()
{
     // destructor -- we need to delete all the nodes in the list
     // (manual garbage collection).  We do this by calling the
     traverse(root);
}

//this method will take in a string as a parameter and insert it accordingly while checking for all possible cases
int BST::insert(const string str)
{
     if (root == NULL) //if there are no nodes on the tree
     {
          node* newNode = new node; //make a new node
          newNode->word = str; //set the new node to the word
          root = newNode; //make root be newnode
          return newNode->count; //return the count of the new node
     }

     node* a = root; //at root
     node* b = NULL; //one behind
     while (a != NULL) //while we don't fall of the leaves
     {
          b = a; //set b to a
          // int cmpr = z.compareTo(a.key);
          if (str == a->word) //if it is the node
          {
               a->count = a->count + 1; //increase count on node
               return a->count; //return the count on the node
          }

          a = (str < a->word) ? a->left : a->right; //if its less than set a to a.left else set to a.right
     }

     if (str < b->word) //if we fell off the tree then compare z to b and if its less set to b.left
     {
          node* newNode = new node; //make a new node
          newNode->word = str; //set the new node to the word
          b->left = newNode; //set b's left link to the newnode
          newNode->parent = b; //make the new nodes parent now b
          return newNode->count; //return the ocunt of the new node
     }
     else //otherwise set b.right to newNode
     {
          node* newNode = new node; //make a new node
          newNode->word = str; //set the new node to the word
          b->right = newNode; //set b's right link to the newnode
          newNode->parent = b; //make the new nodes parent now b
          return newNode->count; //return the count of the new node
     }
}

//this method will remove a node from the tree, delete it, and then reconnect the remaining part back together
int BST::remove(const string word)
{
     node* a = root; //at root
     while (a != NULL) //while we don't fall of the leaves
     {
          if (word == a->word) //if it is the node
          {
               if (a->count > 1) //if there isn't only one occurence of the word
               {
                    a->count--; //dec the count
                    return a->count; //return the count
               }

               if (a->left == NULL && a->right == NULL) //if it has no children
               {
                    if (a->parent == NULL) //if it is the root node
                    {
                         delete a; //delete the node
                         root = NULL; //set root to null
                         return 0; //return 0 since we deleted the node
                    }
                    if (a->parent->left == a) //if it is the left child of its parent
                    {
                         a->parent->left = NULL; //set parent left to null
                    }
                    else //otherwise it is the right child of its parent
                    {
                         a->parent->right = NULL; //set parent right to null
                    }
                    delete a; //delete the node
                    return 0; //return 0 since we deleted the node
               }

               if (a->left == NULL && a->right != NULL) //if the node has only a right child
               {
                    if (a->parent == NULL) //if it is the root node
                    {
                         root = a->right; //set root to right child
                         a->right->parent = NULL; //set parent of right child to null
                         delete a; //delete the node
                         return 0; //return 0 since we deleted the node
                    }
                    if (a->parent->left == a) //if it is the left child of its parent
                    {
                         a->parent->left = a->right; //set parent left to null
                         a->right->parent = a->parent;
                    }
                    else //otherwise it is the right child of its parent
                    {
                         a->parent->right = a->right; //set parent right to null
                         a->right->parent = a->parent;
                    }
                    delete a; //delete the node
                    return 0; //return 0 since we deleted the node
               }

               if (a->left != NULL && a->right == NULL) //if the node has only a left child
               {
                    if (a->parent == NULL) //if it is the root node
                    {
                         root = a->left; //set root to left child
                         a->left->parent = NULL; //set parent of right child to null
                         delete a; //delete the node
                         return 0; //return 0 since we deleted the node
                    }

                    if (a->parent->left == a) //if it is the left child of its parent
                    {
                         a->parent->left = a->left; //set parent left to null
                         a->left->parent = a->parent;
                    }
                    else //otherwise it is the right child of its parent
                    {
                         a->parent->right = a->left; //set parent right to null
                         a->left->parent = a->parent;
                    }
                    delete a; //delete the node
                    return 0; //return 0 since we deleted the node
               }

               node* y = new node; //make a new node
               node* parent = a->parent; //make a node to hold a's parent
               node* aCopy = a; //make a copy of a
               if (a->left != NULL && a->right != NULL) //if the node has both children
               {
                    node* y = a->right; // Go to the right child
                    if (y->left == NULL)
                    {
                         a->count = y->count; // Copy the count from the leftmost child to a
                         a->word = y->word; // Copy the word from the leftmost child to a
                         a->right = y->right; // Set the right child of a to the right child of y
                         delete y;
                         return 0;
                    }
                    while (y->left != NULL) // Go to the leftmost child
                    {
                         y = y->left;
                    }
                    a->count = y->count; // Copy the count from the leftmost child to a
                    a->word = y->word; // Copy the word from the leftmost child to a
                    a->right->left = a->right->left->right;
                    delete y;
                    return 0;

               }
          }
          a = (word < a->word) ? a->left : a->right; //if its less than set a to a.left else set to a.right
     }
     return -1; //uf not found, return -1
}

//this method will search the tree for the word given in the parameters and will either return 0 if its not found or the count on the node
int BST::search(const string word)
{
     node* a = root; //at root
     while (a != NULL) //while we don't fall of the leaves
     {
          if (word == a->word) //if it is the node
          {
               return a->count; //return count on node
          }
          a = (word < a->word) ? a->left : a->right; //if its less than set a to a.left else set to a.right
     }
     return 0; //if its 0 then its not found
}

//this method will search the tree for the word given in the parameters and will return a blank space if it is not found or the word of the successor node
string BST::next(const string word)
{
     node* a = root; //at root
     while (a != NULL) //while we don't fall of the leaves
     {
          if (word == a->word) //if it is the node
          {
               if (a->right != NULL) // If a has a right child
               {
                    a = a->right; // Go to the right child
                    while (a->left != NULL) // Go to the leftmost child
                    {
                         a = a->left;
                    }
                    return a->word;
               }

               node* y = a->parent; // a has no right child; go up
               while (y != NULL && a == y->right)
               {
                    a = y;
                    y = y->parent;
               }
               if (y == NULL) // If we reached the root and there is no next node
               {
                    return " "; // Return NULL
               }
               return y->word; // Return the word of the parent
          }
          a = (word < a->word) ? a->left : a->right; //if its less than set a to a.left else set to a.right
     }
     return " "; // If the word is not found, return NULL
}

//this method will practically do the same as the successor or next method but with predecessor instead
string BST::prev(const string word)
{
     node* a = root; //at root
     while (a != NULL) //while we don't fall of the leaves
     {
          if (word == a->word) //if it is the node
          {
               if (a->left != NULL) // If a has a left child
               {
                    a = a->left; // Go to the left child
                    while (a->right != NULL) // Go to the rightmost child
                    {
                         a = a->right;
                    }
                    return a->word; // Return the word of the rightmost child
               }
               node* y = a->parent; // a has no right child; go up
               while (y != NULL && a == y->left)
               {
                    a = y;
                    y = y->parent;
               }
               if (y == NULL) // If we reached the root and there is no next node
               {
                    return ""; // Return NULL
               }
               return y->word;
          }
          a = (word < a->word) ? a->left : a->right; //if its less than set a to a.left else set to a.right
     }
     return ""; // If the word is not found, return NULL
}

// this method will search for the word in the parameters then return the parent of the node if it exists, otherwise return a blank space
string BST::parent(string word)
{
     node* a = root; //at root
     while (a != NULL) //while we don't fall of the leaves
     {
          if (word == a->word) //if it is the node
          {
               if (a->parent == NULL)
               {
                    return "";
               }

               return a->parent->word; //return the word of the parent
          }
          a = (word < a->word) ? a->left : a->right; //if its less than set a to a.left else set to a.right
     }
     return ""; //if we fall off the tree then return blank line
}

// this method will search for the word in the parameters then return the left and right child of the node if they exist, otherwise return blank
string BST::child(const string word)
{
     node* a = root; //at root
     string output;
     while (a != NULL) //while we don't fall of the leaves
     {
          if (word == a->word) //if it is the node
          {
               if (a->left == NULL)
               {
                    output = "NULL, ";
               }
               else
               {
                    output = a->left->word + ", ";
               }

               if (a->right == NULL)
               {
                    output += "NULL";
               }
               else
               {
                    output += a->right->word;
               }

               return output; //return the word of the parent
          }
          a = (word < a->word) ? a->left : a->right; //if its less than set a to a.left else set to a.right
     }
     return ""; //if we fall off the tree then return blank line
}

//this method will return the minimum word in the tree, or a blank space if there are no nodes and it will start at the root
string BST::min()
{
     if (root == NULL) //if there are no nodes on the tree
     {
          return " ";
     }

     if (root->left == NULL) //if there is no left node
     {
          return root->word;
     }

     node* a = root;
     while (a->left != NULL) //while we don't fall off the left
     {
          a = a->left; //set a to a.left
     }
     return a->word; //return the word
}

//this method will return the maximum word in the tree, or a blank space if there are no nodes and it will start at the root
string BST::max()
{
     if (root == NULL) //if there are no nodes on the tree
     {
          return " ";
     }

     if (root->right == NULL) //if there is no right node
     {
          return root->word;
     }
     node* a = root;
     while (a->right != NULL) //while we don't fall off the left
     {
          a = a->right; //set a to a.right
     }
     return a->word; //return the word
}

//this method will call the traverse method to delete every node in a recursive manner
void BST::clear()
{
     traverse(root);
     root = NULL;
     return;
}

//this method will traverse the tree and print out the words in it along with their counts
void BST::list()
{
     if (root == NULL) //if there are no nodes on the tree
     {
          cout << "Set is empty" << endl; //print the set is empty
          return;
     }

     cout << "Set contains: "; //otherwise start with set contains
     traverseforlist(root); //call traverseforlist to print out the words in the tree
     return;
}

//this method will traverse the tree and delete every node using recursion
void BST::traverse(node*& n)
{
     if (n == NULL) return; //if we hit the null node case return
     traverse(n->left); //recursive call left
     traverse(n->right); //recursive call right
     delete n; //delete the node
     n = NULL; //set n to null
}

void BST::traverseforlist(node* n)
{
     if (n == NULL) return; //if we hit the null node case return
     traverseforlist(n->left); //recursive call left
     counter++; //increment the counter for the number of nodes
     if (n->word == max()) //if we hit the max node
     {
          cout << "(" << counter << ") " << n->word << " " << n->count << endl; //output without a comma
          counter = 0; //reset counter for next time
          return;
     }
     cout << "(" << counter << ") " << n->word << " " << n->count << ", "; //print out the counter, word, and the count
     traverseforlist(n->right); //recursive call right
}

