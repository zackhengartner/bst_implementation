// ===================================================================================================
//
// BST.h
// 
// this file contains the interface for the BST object. It also includes the struct node.
//
// Author:    Zackery Hengartner
// Date:      6/1/2025

#pragma once
#include <string>

using namespace std;

class BST        // Definition for the unsorted Linked List class
{
public:
     BST();                    // Constructor -- initalize an empty list
     ~BST();                    // Destructor  -- delete all nodes (manual garbage collection)
     int insert(const string word);    // Add word (if already in list, just increment its count)
     int remove(const string word);    // Remove word (decrement count; if count-->0, actually delete node); returns new count for word
     int search(const string word);
     string next(const string word);
     string prev(const string word);
     string parent(string word);
     string child(const string word);
     string min();
     string max();
     void list();
     void clear();

private:

     // define node as struct as it is a lot easier than making a header file and cpp file when struct works just fine
     struct node
     {
          //these nodes contain a word as a key, a count for the amount of occurences, left, right, and parent pointers. 
          string word;
          int    count = 1;
          node* left = NULL;
          node* right = NULL;
          node* parent = NULL;
     };
     node* root = NULL;    // a pointer to the first node, if there IS one
     void traverse(node*& n); // a private method to traverse the tree and print out the words in it
     void traverseforlist(node* n); // a private method to traverse the tree and print out the words in it for list
     int counter = 0; //counter for the traverseforlist method to count the number of nodes
};