
    struct Node {
        int key;
        Node* left;
        Node* right;
        int height;
    };

    Node* createNode(int key) {
        Node* newNode = new Node();
        newNode->key = key;
        newNode->left = nullptr;
        newNode->right = nullptr;
        newNode->height = 1;
        return newNode;
    }

    int getHeight(Node* node) {
        if (node == nullptr) {
            return 0;
        }
        return node->height;
    }

    void updateHeight(Node* node) {
        node->height = 1 + std::max(getHeight(node->left), getHeight(node->right));
    }

    Node* rightRotate(Node* y) {
        Node* x = y->left;
        Node* T2 = x->right;

        x->right = y;
        y->left = T2;

        updateHeight(y);
        updateHeight(x);

        return x;
    }  

    Node* leftRotate(Node* x) {
        Node* y = x->right;
        Node* T2 = y->left;

        y->left = x;
        x->right = T2;

        updateHeight(x);
        updateHeight(y);

        return y;
    }

    Node* insert(Node* root, int key) {
        // Implementa la inserción aquí
        // ...
    }

    void inorderTraversal(Node* root) {
        if (root == nullptr) {
            return;
        }
        inorderTraversal(root->left);
        std::cout << root->key << " ";
        inorderTraversal(root->right);
    }

    int main() {
        Node* root = nullptr;

        root = insert(root, 10);
        root = insert(root, 20);
        root = insert(root, 30);
        // Inserta más nodos según tus necesidades

        std::cout << "Inorder traversal of the AVL tree: ";
        inorderTraversal(root);
        std::cout << std::endl;

        return 0;
    }
/*
Origen: Conversación con Bing, 26/3/2024
(1) Árboles AVL: rotaciones, inserción y eliminación con ejemplo de C++. https://www.guru99.com/es/avl-tree.html.
(2) mcante/Arboles-AVL: Código de C++ para generar un árbol AVL - GitHub. https://github.com/mcante/Arboles-AVL.
(3) Código de C/Visual C - Arbol AVL en C++ - La Web del Programador. https://www.lawebdelprogramador.com/codigo/C-Visual-C/5073-Arbol-AVL-en-C.html.
(4) Capítulo 8 Árboles AVL - Con Clase. https://conclase.net/c/edd/cap8.
(5) árbol avl en c++ código|Árbol binario en C - Inserción y recorrido - Parzibyte's blog. https://parzibyte.me/blog/2019/12/05/arbol-binario-c-insercion-recorrido/.
(6) árbol avl en c++ código|Mapa Conceptual de Un Arbol Avl - [PDF Document]. https://vdocuments.mx/mapa-conceptual-de-un-arbol-avl.html.
(7) árbol avl en c++ código|C - Árbol binario de cadenas - Parzibyte's blog. https://parzibyte.me/blog/2021/01/13/c-arbol-binario-cadenas/.
(8) árbol avl en c++ código|Árbol binario en c++ - Estructura de datos Arboles Binarios Isaac .... https://www.studocu.com/es-mx/document/universidad-autonoma-de-ciudad-juarez/estructuras-de-datos/arbol-binario-en-c/74198157.
(9) árbol avl en c++ código|Ordenar arreglo de structs en C - Parzibyte's blog. https://parzibyte.me/blog/2020/12/30/ordenar-arreglo-structs-c/.
(10) árbol avl en c++ código|C - Codificación de texto con matriz - Parzibyte's blog. https://parzibyte.me/blog/2021/08/08/c-codificacion-texto-matriz/.
(11) github.com. https://github.com/adichopra11/DSA-Assignments/tree/725ff07ab8389cb75fd4d3c41b0db7da0bf56d28/datastructures%2Fbst.c.
(12) github.com. https://github.com/cs-utcn-groups/2-dsa/tree/6d99ae49b05464eb020791adcd3053f5b3bc425b/30412%2FKeresztes%20Beata%2FAssignment4%2Finsert.c.
(13) github.com. https://github.com/pamd/foo/tree/52ce658f3adac4aa618706d1256ead26e90ab6fe/mitbbs%2Fsrc%2Favl_tree.cpp.
*/