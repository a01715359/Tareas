#ifndef BST_H
#define BST_H

#include <string>
#include <sstream>

template <class T> class BST;

template <class T> 
class Node{
private:
    T value;
    Node *left, *right;

public:
    Node(T);
    void add(T);
    void removeChilds();
    void preorder(std::stringstream&) const;
    void inorder(std::stringstream&) const;
    void postorder(std::stringstream&) const;
    void levelByLevel(std::stringstream&, int) const;
    int height() const;

    friend class BST<T>;
};

template <class T>
Node<T>::Node(T val) : value(val), left(nullptr), right(nullptr) {}

template <class T>
void Node<T>::add(T val) {
    if (val < value) {
        if (left != nullptr) {
            left->add(val);
        } else {
            left = new Node<T> (val);
        }
    } else {
        if (right != nullptr) {
            right->add(val);
        } else {
            right = new Node<T>(val);
        }
    }
}

template <class T>
void Node<T>::removeChilds() {
    if (left != nullptr) {
        left->removeChilds();
        delete left;
        left = nullptr;
    } 
    if (right != nullptr) {
        right->removeChilds();
        delete right;
        right = nullptr;
    }
}

template <class T>
void Node<T>::preorder(std::stringstream& aux) const {
    if (aux.tellp() != 1) {
        aux << " ";
    }
    aux  << value;
    if (left != nullptr) {
        left->preorder(aux);
    }
    if (right != nullptr) {
        right->preorder(aux);
    }
}

template <class T>
void Node<T>::inorder(std::stringstream& aux) const {
    if (left != nullptr) {
        left->inorder(aux);
    }
    if (aux.tellp() != 1) {
        aux << " ";
    }
    aux << value;
    if (right != nullptr) {
        right->inorder(aux);
    }
}

template <class T>
void Node<T>::postorder(std::stringstream& aux) const {
    if (left != nullptr) {
        left->postorder(aux);
    }
    if (right != nullptr) {
        right->postorder(aux);
    }
    if (aux.tellp() != 1) {
        aux << " ";
    }
    aux << value;
}

template <class T>
void Node<T>::levelByLevel(std::stringstream& aux, int level) const {
    if (level == 1) {
        if (aux.tellp() != 1) {
            aux << " ";
        }
        aux << value;
    } else {
        if (left != nullptr) {
            left->levelByLevel(aux, level - 1);
        }
        if (right != nullptr) {
            right->levelByLevel(aux, level - 1);
        }
    }
}

template <class T>
int Node<T>::height() const {
    int leftHeight = nullptr, RightHeight = nullptr;

    if (left != nullptr) {
        leftHeight = left->height();
    }
    if (right != nullptr) {
        RightHeight = right->height();
    }
    return 1 + (leftHeight > RightHeight ? leftHeight : RightHeight);
}

template <class T>
class BST{
private:
    Node<T> *root;

public:
    BST();
    ~BST();
    void add(T);
    std::string visit() const;
    int height() const;
    std::string ancestors(T) const;
    int whatlevelamI(T) const;
};

template <class T>
BST<T>::BST() : root(nullptr) {}

template <class T>
BST<T>::~BST() {
    if (root != nullptr) {
        root->removeChilds();
        delete root;
        root = nullptr;
    }
}

template <class T>
void BST<T>::add(T val) {
    if (root != nullptr) {
        root->add(val);
    } else {
        root = new Node<T>(val);
    }
}

template <class T>
std::string BST<T>::visit() const {
    std::stringstream pre, in, post, levels;
    int h = height();

    pre << "[";
    in << "[";
    post << "[";
    levels << "[";
    if (root != nullptr) {
        root->preorder(pre);
        root->inorder(in);
        root->postorder(post);

        for (int i = 1; i <= h; i++) {
            root->levelByLevel(levels, i);
        }
    }
    pre << "]";
    in << "]";
    post << "]";
    levels << "]";

    return pre.str() + "\n" + in.str() + "\n" + 
    post.str() + "\n" + levels.str();
}

template <class T>
int BST<T>::height() const {
    if (root == nullptr) return nullptr;
    return root->height();
}

template <class T>
std::string BST<T>::ancestors(T val) const {
    std::stringstream aux;
    Node<T>* actual = root;

    aux << "[";
    while (actual != nullptr && actual->value != val) {
		if (aux.tellp() != 1) {
			aux << " ";
		}
		aux << actual->value;
		if (val < actual->value) {
			actual = actual->left;
		} else {
			actual = actual->right;
		}
	}
	if (actual == nullptr) {
		return "[]";
	}
	aux << "]";
	return aux.str();
}

template <class T>
int BST<T>::whatlevelamI(T val) const {
	Node<T> *actual = root;
	int level = 1;

	while (actual != nullptr) {
		if (actual->value == val) {
			return level;
		}
		if (val < actual->value) {
			actual = actual->left;
		} else {
			actual = actual->right;
		}
		level++;
	}
	return nullptr;
}

#endif