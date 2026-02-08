// ===================================================================================================
//
// main.cpp
// 
// This file includes the main method for the BST program. It will allow users to use the console input to achieve a variety of functionality with the BST.
// It will include commands such as insert, delete, search, next, prev, parent, child, min, max, list, clear, and help. The user can infinitely input commands until they type "quit" to exit the program.
// Once the quit is entered, the program will call the destructor to clean up the memory used by the BST.
//
// Author:    Zackery Hengartner
// Date:      6/1/2025

#include <iostream>
#include <string>
#include "BST.h"

using namespace std;

int main()
{
     BST bst; //instantiate a new BST object
     string x; //variable to hold the first word from input
     string y; //variable to hold the second word from input
     do //do while loop to take in atleast one instance of x and possibly y and then do that over and over until quit is called
     {
          cin >> x; //takes in the first word from input

          //coverts string to lowercase
          for (int i = 0; i < x.length(); i++)
          {
               x[i] = tolower(x[i]);
          }

          //checks if string is one of the commands that require a second input
          if (x == "insert" || x == "delete" || x == "search" || x == "next" || x == "prev" || x == "parent" || x == "child")
          {
               cin >> y; //takes in the second word from input
          }

          if (x == "quit")
          {
               break; //breaks the do while loop
          }
          else if (x == "insert")
          {
               int count = bst.insert(y); //calls the insert method and set that return to count
               cout << y << " " << count << endl; //outputs the word and the count
          }
          else if (x == "delete")
          {
               int count = bst.remove(y); //calls the remove method and set that return to count
               cout << y << " " << count << endl; //outputs the word and the count
          }
          else if (x == "search")
          {
               int count = bst.search(y); //calls the search method and set that return to count
               cout << y << " " << count << endl; //outputs the word and the count
          }
          else if (x == "min")
          {
               string s = bst.min(); //calls the min method and sets that return to s
               cout << s << endl; //outputs the min word
          }
          else if (x == "max")
          {
               string s = bst.max(); //calls the max method and sets that return to s
               cout << s << endl; //outputs the max word
          }
          else if (x == "next")
          {
               string s = bst.next(y); //calls the next method and sets that return to s
               cout << s << endl; //outputs the successor
          }
          else if (x == "prev")
          {
               string s = bst.prev(y); //calls the prev method and sets that return to s
               cout << s << endl; //outputs the predecessor
          }
          else if (x == "list")
          {
               bst.list(); //calls the list method to print out all the words in the BST
          }
          else if (x == "parent")
          {
               string s = bst.parent(y); //calls the parent method and sets that return to s
               cout << s << endl; //outputs the parent
          }
          else if (x == "child")
          {
               string s = bst.child(y); //calls the child method and sets that return to s
               cout << s << endl; //outputs the child
          }
          else if (x == "clear")
          {
               bst.clear(); //calls the clear method to delete all nodes in the BST
          }
          else if (x == "help") //list all the commands open to the user
          {
               cout << "insert <value>" << endl;
               cout << "delete <value>" << endl;
               cout << "search <value>" << endl;
               cout << "next <value>" << endl;
               cout << "prev <value>" << endl;
               cout << "parent <value>" << endl;
               cout << "child <value>" << endl;
               cout << "min" << endl;
               cout << "max" << endl;
               cout << "list" << endl;
               cout << "print" << endl;
               cout << "clear" << endl;
               cout << "help" << endl;
               cout << "quit" << endl;
          }
          else //error case for erroneous input from the user
          {

               cout << "this entry was invalid, reinput on the next line" << endl;
          }

     } while (x != "quit");

     bst.~BST(); // Explicitly call destructor to clean up memory
}