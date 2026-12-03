#include "RedBlackTree.h"
#include <stdexcept>
#include <string>
#include <cassert>

// Constructor, creates an empty tree.
RedBlackTree::RedBlackTree(){
}

// Another constructor that creates a tree with one initial value.
// Here, we reuse Insert() instead of duplicating the code responsible for creating the first node.
RedBlackTree::RedBlackTree(int value){
    Insert(value);
}

// Destructor, it's called automatically when a RedBlackTree object is destroyed
// It makes sure that all dynamically allocated nodes are released.
RedBlackTree::~RedBlackTree(){
    DeleteSubtree(root);
    // The tree is empty after the program deletes all nodes
    root = nullptr;
    numItems = 0;
}

// Recursively deletes every node in a subtree
void RedBlackTree::DeleteSubtree(RBTNode* node){
    // Base case: there is nothing to delete.
    if(node == nullptr){
        return;}
    // First, delete the entire left subtree
    DeleteSubtree(node->left);
    // Then, delete the right subtree
    DeleteSubtree(node->right);
    // Both children have now been deleted, so we can safely delete this node
    delete node;
}

// Inserts a value into the tree.
void RedBlackTree::Insert(int value){
    RBTNode* parent = nullptr;
    RBTNode* current = root;
    // If the tree is empty, the new node becomes its root.
    while (current != nullptr){
        parent = current;
        if (current->data == value){
            // Duplicate values are not allowed according to the assignment!
            throw std::invalid_argument("Duplicate values are not allowed.");
        }

        if (value < current->data){
            current = current->left;
        }else{
            current = current->right;
        }
    }
    RBTNode* newNode = new RBTNode{value, COLOR_RED, nullptr, nullptr, parent};
    if (parent == nullptr){
        root = newNode;
    }else if(value < parent->data){
        parent->left = newNode;
    }else{
        parent->right = newNode;
    }
    numItems++;
    FixInsert(newNode);
        return;
    }

// Left rotation.
void RedBlackTree::RotateLeft(RBTNode* node){
    RBTNode* pivot = node->right;
    node->right = pivot->left;

    if(pivot->left != nullptr){
        pivot->left->parent = node;
    }

    pivot->parent = node->parent;
    if(node->parent == nullptr){
        root = pivot;
    }
    else if(node == node->parent->left){
        node->parent->left = pivot;
    }else{
        node->parent->right = pivot;
    }
    pivot->left = node;
    node->parent = pivot;
}

// Right rotation.
void RedBlackTree::RotateRight(RBTNode* node){
    RBTNode* pivot = node->left;
    node->left = pivot->right;

    if(pivot->right != nullptr){
        pivot->right->parent = node;
    }
    pivot->parent = node->parent;

    if(node->parent == nullptr){
        root = pivot;
    }else if(node == node->parent->right){
        node->parent->right = pivot;
    }else{
        node->parent->left = pivot;
    }

    pivot->right = node;
    node->parent = pivot;
}

// Restores red-black properties after insertion
void RedBlackTree::FixInsert(RBTNode* node){
    while (node != root && node->parent != nullptr && node->parent->color == COLOR_RED){
        RBTNode* parent = node->parent;
        RBTNode* grandparent = parent->parent;
        if(parent == grandparent->left){
            RBTNode* uncle = grandparent->right;
            if(uncle != nullptr && uncle->color == COLOR_RED){
                parent->color = COLOR_BLACK;
                uncle->color = COLOR_BLACK;
                grandparent->color = COLOR_RED;

                node = grandparent;
            }else{
                if(node == parent->right){
                    node = parent;
                    RotateLeft(node);

                    parent = node->parent;
                    grandparent = parent->parent;
                }
                parent->color = COLOR_BLACK;
                grandparent->color = COLOR_RED;

                RotateRight(grandparent);
            }
        }else{
            RBTNode* uncle = grandparent->left;
            if(uncle != nullptr && uncle->color == COLOR_RED){
                parent->color = COLOR_BLACK;
                uncle->color = COLOR_BLACK;
                grandparent->color = COLOR_RED;
                node = grandparent;
            }else{
                    if (node == parent->left){
                    node = parent;
                    RotateRight(node);

                    parent = node->parent;
                    grandparent = parent->parent;
                }
                parent->color = COLOR_BLACK;
                grandparent->color = COLOR_RED;

                RotateLeft(grandparent);
            }
        }
    }
    root->color = COLOR_BLACK;
}

// Replaces oldNode with newNode in the tree.
// This function also updates the parent pointer.
void RedBlackTree::Transplant(RBTNode* oldNode, RBTNode* newNode){

    // If oldNode is the root, newNode becomes the new root.
    if(oldNode->parent == nullptr){
        root = newNode;
    }
    // If oldNode is a left child, replace the left child.
    else if(oldNode == oldNode->parent->left){
        oldNode->parent->left = newNode;
    }
    // Otherwise, replace the right child.
    else{
        oldNode->parent->right = newNode;
    }

    // Give the new node the same parent.
    if(newNode != nullptr){
        newNode->parent = oldNode->parent;
    }
}


// Fixes the Red-Black Tree after deleting a black node.
// A nullptr is treated as a black node.
void RedBlackTree::FixRemove(RBTNode* node, RBTNode* parent, bool nodeIsLeft){
    // Keep fixing the tree while the node is not the root and is black.
    while(node != root && (node == nullptr || node->color == COLOR_BLACK)){
        if(parent == nullptr){
            break;
        }

        // Decide which side the node is on.nodeIsLeft is used when node is nullptr.
        bool isLeft;
        if(node != nullptr){
            isLeft = (node == parent->left);
        }else{
            isLeft = nodeIsLeft;
        }

        if(isLeft){
            // The sibling is on the right.
            RBTNode* sibling = parent->right;

            // Case 1: sibling is red.
            // Rotate to make the sibling black.
            if(sibling != nullptr && sibling->color == COLOR_RED){
                sibling->color = COLOR_BLACK;
                parent->color = COLOR_RED;
                RotateLeft(parent);
                sibling = parent->right;
            }

            // Case 2: sibling is nullptr.
            if(sibling == nullptr){
                node = parent;
                parent = node->parent;

                if(parent != nullptr){
                    nodeIsLeft = (node == parent->left);
                }
            }
            // Case 3: both of sibling's children are black.
            else if((sibling->left == nullptr ||
                     sibling->left->color == COLOR_BLACK) &&
                    (sibling->right == nullptr ||
                     sibling->right->color == COLOR_BLACK)){

                sibling->color = COLOR_RED;

                node = parent;
                parent = node->parent;

                if(parent != nullptr){
                    nodeIsLeft = (node == parent->left);
                }
            }
            else{
                // Case 4: sibling's right child is black.
                // Rotate sibling first to prepare for the final rotation.
                if(sibling->right == nullptr ||
                   sibling->right->color == COLOR_BLACK){

                    if(sibling->left != nullptr){
                        sibling->left->color = COLOR_BLACK;
                    }

                    sibling->color = COLOR_RED;
                    RotateRight(sibling);
                    sibling = parent->right;
                }

                // Final recoloring and rotation.
                sibling->color = parent->color;
                parent->color = COLOR_BLACK;

                if(sibling->right != nullptr){
                    sibling->right->color = COLOR_BLACK;
                }

                RotateLeft(parent);

                node = root;
                parent = nullptr;
            }
        }
        else{
            // Mirror cases: the sibling is on the left.
            RBTNode* sibling = parent->left;

            // Case 1: sibling is red.
            if(sibling != nullptr && sibling->color == COLOR_RED){
                sibling->color = COLOR_BLACK;
                parent->color = COLOR_RED;
                RotateRight(parent);
                sibling = parent->left;
            }

            // Case 2: sibling is nullptr.
            if(sibling == nullptr){
                node = parent;
                parent = node->parent;
                if(parent != nullptr){
                    nodeIsLeft = (node == parent->left);
                }
            }
            // Case 3: both children of sibling are black.
            else if((sibling->left == nullptr ||
                     sibling->left->color == COLOR_BLACK) &&
                    (sibling->right == nullptr ||
                     sibling->right->color == COLOR_BLACK)){
                sibling->color = COLOR_RED;
                node = parent;
                parent = node->parent;
                if(parent != nullptr){
                    nodeIsLeft = (node == parent->left);
                }
            }
            else{
                // Case 4: sibling's left child is black.
                if(sibling->left == nullptr ||
                   sibling->left->color == COLOR_BLACK){

                    if(sibling->right != nullptr){
                        sibling->right->color = COLOR_BLACK;
                    }
                    sibling->color = COLOR_RED;
                    RotateLeft(sibling);
                    sibling = parent->left;
                }
                // Final recoloring and rotation.
                sibling->color = parent->color;
                parent->color = COLOR_BLACK;

                if(sibling->left != nullptr){
                    sibling->left->color = COLOR_BLACK;
                }
                RotateRight(parent);
                node = root;
                parent = nullptr;
            }
        }
    }
    // The root must always be black.
    if(node != nullptr){
        node->color = COLOR_BLACK;
    }
    if(root != nullptr){
        root->color = COLOR_BLACK;
    }
}

// Removes a value from the tree.
void RedBlackTree::Remove(int data){
    // Find the node that we want to remove.
    RBTNode* node = FindNode(data);

    // If the value does not exist, there is nothing to remove.
    if(node == nullptr){
        return;
    }

    RBTNode* movedNode = node;
    int originalColor = movedNode->color;
    RBTNode* child = nullptr;
    RBTNode* childParent = nullptr;

    // This remembers which side the missing node was on when child is nullptr.
    bool childIsLeft = false;

    // CASE 1: The node has no left child.
    if(node->left == nullptr){
        child = node->right;
        childParent = node->parent;
        if(childParent != nullptr){
            childIsLeft = (node == childParent->left);
        }
        Transplant(node, node->right);
    }

    // CASE 2: The node has no right child.
    else if(node->right == nullptr){
        child = node->left;
        childParent = node->parent;
        if(childParent != nullptr){
            childIsLeft = (node == childParent->left);
        }
        Transplant(node, node->left);
    }

    // CASE 3: The node has two children.
    else{
        // Find the inorder successor:
        // the smallest node in the right subtree.
        movedNode = MinimumNode(node->right);
        originalColor = movedNode->color;
        // The successor can only have a right child.
        child = movedNode->right;
        if(movedNode->parent == node){
            // The successor is the direct right child of node.
            childParent = movedNode;
            childIsLeft = false;
            if(child != nullptr){
                child->parent = movedNode;
            }
        }
        else{
            // The successor is deeper in the right subtree.
            childParent = movedNode->parent;
            childIsLeft = (movedNode == childParent->left);
            Transplant(movedNode, movedNode->right);

            // Attach the original right subtree to the successor.
            movedNode->right = node->right;
            movedNode->right->parent = movedNode;
        }

        // Put the successor where the deleted node was.
        Transplant(node, movedNode);

        movedNode->left = node->left;
        movedNode->left->parent = movedNode;

        // The successor takes the deleted node's color.
        movedNode->color = node->color;

        // If child exists, use its actual parent.
        if(child != nullptr){
            childParent = child->parent;
        }
    }
    // We no longer need the original node.
    delete node;
    numItems--;
    // Removing a black node may break the red-black rules.
    // A red node can be removed without this fix.
    if(originalColor == COLOR_BLACK){
        FixRemove(child, childParent, childIsLeft);
    }
}

// Searches for a node with the given value
RBTNode* RedBlackTree::FindNode(int value) const{
    RBTNode* current = root;
    while (current != nullptr){
        if (current->data == value){
            return current;
        }
        if (value < current->data){
            current = current->left;
        }else{
            current = current->right;
        }
    }
    return nullptr;
}

// Finds the smallest node.
RBTNode* RedBlackTree::MinimumNode(RBTNode* node) const{
    if(node == nullptr){
        return nullptr;
    }
    while(node->left != nullptr){
        node = node->left;
    }

    return node;
}

// Finds the largest node
RBTNode* RedBlackTree::MaximumNode(RBTNode* node) const{
    if(node == nullptr){
        return nullptr;
    }

    while(node->right != nullptr){
        node = node->right;
    }

    return node;
}

// Makes a copy of a subtree.
// Each copied node gets its own memory and keeps its original color.
RBTNode* RedBlackTree::CopySubtree(RBTNode* node, RBTNode* parent){
    if(node == nullptr){
        return nullptr;
    }

    RBTNode* newNode = new RBTNode{
        node->data,
        node->color,
        nullptr,
        nullptr,
        parent
    };

    newNode->left = CopySubtree(node->left, newNode);
    newNode->right = CopySubtree(node->right, newNode);

    return newNode;
}

// Copy constructor.
RedBlackTree::RedBlackTree(const RedBlackTree& other){
    root = CopySubtree(other.root, nullptr);
    numItems = other.numItems;
}

// Checks whether a value exists in the tree.
bool RedBlackTree::Contains(int value) const{
    return FindNode(value) != nullptr;
}

// Returns the smallest value in the tree.
int RedBlackTree::GetMin() const{
    RBTNode* node = MinimumNode(root);

    if(node == nullptr){
        throw std::runtime_error("The tree is empty.");
    }

    return node->data;
}

// Returns the largest value in the tree.
int RedBlackTree::GetMax() const{
    RBTNode* node = MaximumNode(root);

    if(node == nullptr){
        throw std::runtime_error("The tree is empty.");
    }

    return node->data;
}

// Returns the number of nodes.
// We do not need to visit every node because numItems is already updated.
unsigned long long int RedBlackTree::Size() const{
    return numItems;
}

// inorder:  Left -> Root -> Right
// and recursion allows us to process every subtree using the same logic
std::string RedBlackTree::ToInfixString(RBTNode* n) const{
    // Base case: an empty subtree contributes nothing
    if (n == nullptr){
        return "";
    }
    // Visit left subtree first
    std::string result = ToInfixString(n->left);
    // Add the current node. The space and color letter are required by the tests
    result += " ";
    // the "?" symbol is a "ternary operator" that is checking the condition. if true, then "B", if false, then "R"
    result += (n->color == COLOR_BLACK) ? "B" : "R";
    result += std::to_string(n->data);
    result += " ";
    // Visit right subtree
    result += ToInfixString(n->right);

    return result;
}

// preorder: Root -> Left -> Right
std::string RedBlackTree::ToPrefixString(RBTNode* n) const{
    if (n == nullptr){
        return "";
    }

    std::string result = " ";
    result += (n->color == COLOR_BLACK) ? "B" : "R";
    result += std::to_string(n->data);
    result += " ";
    result += ToPrefixString(n->left);
    result += ToPrefixString(n->right);

    return result;
}

// postorder: Left -> Right -> Root
std::string RedBlackTree::ToPostfixString(RBTNode* n) const{
    if (n == nullptr){
        return "";
    }
    std::string result = ToPostfixString(n->left);
    result += ToPostfixString(n->right);
    result += " ";
    result += (n->color == COLOR_BLACK) ? "B" : "R";
    result += std::to_string(n->data);
    result += " ";

    return result;}
// Tests for some private helper functions. These tests use stack-allocated nodes, so they do not create memory leaks.
void RedBlackTree::PrivateTests(){
    // test 1: FindNode, MinimumNode and MaximumNode
    RedBlackTree searchTree;

    RBTNode leftNode ={
        10, COLOR_RED, nullptr, nullptr, nullptr
    };

    RBTNode rightNode ={
        30, COLOR_RED, nullptr, nullptr, nullptr
    };

    RBTNode centerNode ={
        20, COLOR_BLACK, &leftNode, &rightNode, nullptr
    };

    leftNode.parent = &centerNode;
    rightNode.parent = &centerNode;

    searchTree.root = &centerNode;
    searchTree.numItems = 3;

    assert(searchTree.FindNode(20) == &centerNode);
    assert(searchTree.FindNode(10) == &leftNode);
    assert(searchTree.FindNode(100) == nullptr);
    assert(searchTree.MinimumNode(&centerNode) == &leftNode);
    assert(searchTree.MaximumNode(&centerNode) == &rightNode);

    // Test 2: RotateLeft and RotateRight
    RedBlackTree rotationTree;

    RBTNode left ={
        10, COLOR_RED, nullptr, nullptr, nullptr
    };

    RBTNode middle ={
        20, COLOR_BLACK, &left, nullptr, nullptr
    };

    RBTNode right ={
        30, COLOR_RED, nullptr, nullptr, &middle
    };

    middle.parent = nullptr;
    middle.right = &right;
    left.parent = &middle;

    rotationTree.root = &middle;
    rotationTree.numItems = 3;

    rotationTree.RotateLeft(&middle);
    assert(rotationTree.root == &right);
    assert(right.left == &middle);
    assert(middle.parent == &right);
    rotationTree.RotateRight(&right);
    assert(rotationTree.root == &middle);
    assert(middle.right == &right);
    assert(right.parent == &middle);

    // Test 3: FixInsert
    // A red parent and red child in a left-left configuration
    // should be fixed by recoloring and a right rotation.
    RedBlackTree fixTree;

    RBTNode child ={
        5, COLOR_RED, nullptr, nullptr, nullptr
    };

    RBTNode parent ={
        10, COLOR_RED, &child, nullptr, nullptr
    };

    RBTNode grandparent ={
        20, COLOR_BLACK, &parent, nullptr, nullptr
    };

    parent.parent = &grandparent;
    child.parent = &parent;

    fixTree.root = &grandparent;
    fixTree.numItems = 3;

    fixTree.FixInsert(&child);
    assert(fixTree.root == &parent);
    assert(parent.color == COLOR_BLACK);
    assert(grandparent.color == COLOR_RED);
    assert(parent.right == &grandparent);
}

// Sources that I used when writing the code:
// https://www.tutorialspoint.com/data_structures_algorithms/red_black_trees.htm 
// https://www.geeksforgeeks.org/cpp/cpp-ternary-or-conditional-operator/#google_vignette
// https://www.geeksforgeeks.org/dsa/deletion-in-red-black-tree/
// https://pages.cs.wisc.edu/~jinc/?
// https://youtu.be/t-oiZnplv7g?si=SAtShxMrwO1BW72N
// https://youtu.be/yiM8VlIJwms?si=p4iKuXLn8duf30Gl
// https://uwf-fang.github.io/teaching/cpp/memory-man/memory-man-class/?