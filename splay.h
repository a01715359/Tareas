#ifndef SPLAY_H
#define SPLAY_H

#include <string>
#include <sstream>

template <class T> class SplayTree;

template <class T>
class Node {
private:
    T value;
    Node *left, *right, *parent;

    void rot_right();
    void rot_left();
    void splay();

public:
    Node(T);
    void add(T);
    Node<T>* find(T);
    void removeChilds();
    void inorder(std::stringstream&) const;
    void preorder(std::stringstream&) const;

    friend class SplayTree<T>;
};

template <class T>
Node<T>::Node(T val) : value(val), left(0), right(0), parent(0) {}

template <class T>
void Node<T>::add(T val) {
    if (val < value) {
        if (left != 0) {
            left->add(val);
        } else {
            left = new Node<T>(val);
            left->parent = this;
        }
    } else {
        if (right != 0) {
            right->add(val);
        } else {
            right = new Node<T>(val);
            right->parent = this;
        }
    }
}

template <class T>
Node<T>* Node<T>::find(T val) {
    if (val == value) {
        return this;
    } else if (val < value) {
        if (left != 0) {
            return left->find(val);
        } else {
            return 0;
        }
    } else {
        if (right != 0) {
            return right->find(val);
        } else {
            return 0;
        }
    }
}

template <class T>
void Node<T>::rot_right() {
    Node<T>* p = parent;
    if (p == 0) return;
    
    Node<T>* g = p->parent;
    
    p->left = right;
    if (right != 0) {
        right->parent = p;
    }
    
    parent = g;
    if (g != 0) {
        if (g->left == p) {
            g->left = this;
        } else {
            g->right = this;
        }
    }
    
    right = p;
    p->parent = this;
}

template <class T>
void Node<T>::rot_left() {
    Node<T>* p = parent;
    if (p == 0) return;
    
    Node<T>* g = p->parent;
    
    p->right = left;
    if (left != 0) {
        left->parent = p;
    }
    
    parent = g;
    if (g != 0) {
        if (g->left == p) {
            g->left = this;
        } else {
            g->right = this;
        }
    }
    
    left = p;
    p->parent = this;
}

template <class T>
void Node<T>::splay() {
    while (parent != 0) {
        Node<T>* p = parent;
        Node<T>* g = p->parent;
        
        if (g == 0) {
            if (this == p->left) {
                rot_right();
            } else {
                rot_left();
            }
        } else {
            if (this == p->left && p == g->left) {
                p->rot_right();
                rot_right();
            } else if (this == p->right && p == g->right) {
                p->rot_left();
                rot_left();
            } else if (this == p->right && p == g->left) {
                rot_left();
                rot_right();
            } else {
                rot_right();
                rot_left();
            }
        }
    }
}

template <class T>
void Node<T>::removeChilds() {
    if (left != 0) {
        left->removeChilds();
        delete left;
        left = 0;
    }
    if (right != 0) {
        right->removeChilds();
        delete right;
        right = 0;
    }
}

template <class T>
void Node<T>::inorder(std::stringstream &aux) const {
    if (left != 0) {
        left->inorder(aux);
    }
    if (aux.tellp() != 1) {
        aux << " ";
    }
    aux << value;
    if (right != 0) {
        right->inorder(aux);
    }
}

template <class T>
void Node<T>::preorder(std::stringstream &aux) const {
    aux << value;
    if (left != 0) {
        aux << " ";
        left->preorder(aux);
    }
    if (right != 0) {
        aux << " ";
        right->preorder(aux);
    }
}

template <class T>
class SplayTree {
private:
    Node<T> *root;

public:
    SplayTree();
    ~SplayTree();
    bool empty() const;
    void add(T);
    bool find(T);
    void remove(T);
    void removeAll();
    std::string inorder() const;
    std::string preorder() const;
};

template <class T>
SplayTree<T>::SplayTree() : root(0) {}

template <class T>
SplayTree<T>::~SplayTree() {
    removeAll();
}

template <class T>
bool SplayTree<T>::empty() const {
    return (root == 0);
}

template <class T>
void SplayTree<T>::add(T val) {
    if (root != 0) {
        Node<T>* exists = root->find(val);
        if (exists == 0) {
            root->add(val);
            Node<T>* newlyAdded = root->find(val);
            newlyAdded->splay();
            root = newlyAdded;
        } else {
            exists->splay();
            root = exists;
        }
    } else {
        root = new Node<T>(val);
    }
}

template <class T>
bool SplayTree<T>::find(T val) {
    if (root != 0) {
        Node<T>* found = root->find(val);
        if (found != 0) {
            found->splay();
            root = found;
            return true;
        }
    }
    return false;
}

template <class T>
void SplayTree<T>::remove(T val) {
    if (root == 0) return;

    Node<T>* curr = root;
    Node<T>* p = 0;

    while (curr != 0 && curr->value != val) {
        p = curr;
        if (val < curr->value) {
            curr = curr->left;
        } else {
            curr = curr->right;
        }
    }

    if (curr == 0) {
        if (p != 0) {
            p->splay();
            root = p;
        }
        return;
    }

    Node<T>* nodeToSplay = 0;

    if (curr->left != 0 && curr->right != 0) {
        Node<T>* succ = curr->right;
        p = curr;
        while (succ->left != 0) {
            p = succ;
            succ = succ->left;
        }
        
        curr->value = succ->value;
        nodeToSplay = p;
        
        if (p->left == succ) {
            p->left = succ->right;
            if (succ->right != 0) {
                succ->right->parent = p;
            }
        } else {
            p->right = succ->right;
            if (succ->right != 0) {
                succ->right->parent = p;
            }
        }
        delete succ;
    } else {
        Node<T>* child = (curr->left != 0) ? curr->left : curr->right;
        nodeToSplay = curr->parent;

        if (curr->parent == 0) {
            root = child;
            if (root != 0) {
                root->parent = 0;
            }
        } else {
            if (curr->parent->left == curr) {
                curr->parent->left = child;
            } else {
                curr->parent->right = child;
            }
            if (child != 0) {
                child->parent = curr->parent;
            }
        }
        delete curr;
    }

    if (nodeToSplay != 0) {
        nodeToSplay->splay();
        root = nodeToSplay;
    }
}

template <class T>
void SplayTree<T>::removeAll() {
    if (root != 0) {
        root->removeChilds();
        delete root;
        root = 0;
    }
}

template <class T>
std::string SplayTree<T>::inorder() const {
    std::stringstream aux;
    aux << "[";
    if (!empty()) {
        root->inorder(aux);
    }
    aux << "]";
    return aux.str();
}

template <class T>
std::string SplayTree<T>::preorder() const {
    std::stringstream aux;
    aux << "[";
    if (!empty()) {
        root->preorder(aux);
    }
    aux << "]";
    return aux.str();
}

#endif