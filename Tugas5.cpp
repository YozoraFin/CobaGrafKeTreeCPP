#include <iostream>
#include <string>
using namespace std;

struct Edge {
    struct Node *to;
    Edge *next;
};

struct Node {
    string name;
    Edge *edges;
    Node *next;
    bool visited;
};

struct Graph {
    Node *head;
};

struct TreeNode {
    string name;
    TreeNode *parent;
    TreeNode *child;
    TreeNode *sibling;
};

void initGraph(Graph *g) {
    g->head = nullptr;
}

Node *createNode(Graph *g, const string &name) {
    Node *newNode = new Node;
    newNode->name = name;
    newNode->edges = nullptr;
    newNode->next = nullptr;
    newNode->visited = false;

    if (g->head == nullptr) {
        g->head = newNode;
    } else {
        Node *temp = g->head;
        while (temp->next != nullptr)
            temp = temp->next;
        temp->next = newNode;
    }

    cout << "Node \"" << name << "\" berhasil ditambahkan!\n";
    return newNode;
}

Node *findNode(Graph *g, const string &name) {
    Node *temp = g->head;
    while (temp != nullptr) {
        if (temp->name == name)
            return temp;
        temp = temp->next;
    }
    return nullptr;
}

void addEdge(Graph *g, const string &from, const string &to) {
    Node *source = findNode(g, from);
    Node *destination = findNode(g, to);
    if (!source || !destination) {
        cout << "Node tidak ditemukan!\n";
        return;
    }

    // Cek duplikasi edge
    Edge *check = source->edges;
    while (check) {
        if (check->to == destination) {
            cout << "Edge sudah ada!\n";
            return;
        }
        check = check->next;
    }

    Edge *newEdgeD = new Edge;
    newEdgeD->to = destination;
    newEdgeD->next = nullptr;

    Edge *newEdgeS = new Edge;
    newEdgeS->to = source;
    newEdgeS->next = nullptr;

    if (source->edges == nullptr)
        source->edges = newEdgeD;
    else {
        Edge *temp = source->edges;
        while (temp->next != nullptr) temp = temp->next;
        temp->next = newEdgeD;
    }

    if(destination->edges == nullptr)
        destination->edges = newEdgeS;
    else {
        Edge *temp = destination->edges;
        while (temp->next != nullptr) temp = temp->next;
        temp->next = newEdgeS;
    }

    cout << "Berhasil menghubungkan \"" << from << "\" -> \"" << to << "\"\n";
}

void printGraph(Graph *g) {
    Node *temp = g->head;
    cout << "\n=== GRAPH ===\n";
    if (!temp) {
        cout << "(Kosong)\n";
        return;
    }
    while (temp != nullptr) {
        cout << temp->name << " -> ";
        Edge *e = temp->edges;
        if (!e) cout << "(tidak ada koneksi)";
        while (e != nullptr) {
            cout << e->to->name << " ";
            e = e->next;
        }
        cout << endl;
        temp = temp->next;
    }
}

TreeNode *dfsBuildTree(Node *n, TreeNode *parent = nullptr) {
    if (!n) return nullptr;

    TreeNode *tNode = new TreeNode;
    tNode->name = n->name;
    tNode->parent = parent;
    tNode->child = nullptr;
    tNode->sibling = nullptr;

    TreeNode *lastChild = nullptr;

    Edge *e = n->edges;
    while (e != nullptr) {

        TreeNode *p = tNode;
        int nemuParent = 0;

        while (p != nullptr) {
            if (p->name == e->to->name) {
                nemuParent = 1;
                break;
            }
            p = p->parent;
        }

        if (!nemuParent) {
            TreeNode *child = dfsBuildTree(e->to, tNode);

            if (child) {
                if (!tNode->child) tNode->child = child;
                else lastChild->sibling = child;

                lastChild = child;
            }
        }

        e = e->next;
    }

    return tNode;
}

void resetVisited(Graph *g) {
    Node *temp = g->head;
    while (temp) {
        temp->visited = false;
        temp = temp->next;
    }
}

void printTree(TreeNode *root, const string &prefix = "", bool isLast = true) {
    if (!root) return;

    cout << prefix;

    if (isLast)
        cout << "└── ";
    else
        cout << "├── ";

    cout << root->name << endl;

    string newPrefix = prefix + (isLast ? "    " : "│   ");

    TreeNode *child = root->child;
    int count = 0;

    while (child) {
        count++;
        child = child->sibling;
    }

    child = root->child;
    int i = 0;
    while (child) {
        printTree(child, newPrefix, i == count - 1);
        child = child->sibling;
        i++;
    }
}

TreeNode *graphToTree(Graph *g, const string &rootName) {
    resetVisited(g);
    Node *rootNode = findNode(g, rootName);
    if (!rootNode) {
        cout << "Root tidak ditemukan!\n";
        return nullptr;
    }
    return dfsBuildTree(rootNode, nullptr);
}

int main() {
    Graph g;
    initGraph(&g);

    int pilihan;
    string namaNode, from, to, rootName;

    do {
        cout << "\n=== MENU GRAPH KE TREE ===\n";
        cout << "1. Tambah Node\n";
        cout << "2. Hubungkan Node (Add Edge)\n";
        cout << "3. Tampilkan Graph\n";
        cout << "4. Tampilkan Tree (DFS dari Root)\n";
        cout << "5. Tambah otomatis\n";
        cout << "6. Selesai\n";
        cout << "Pilih opsi: ";
        cin >> pilihan;
        cin.ignore();

        switch (pilihan) {
        case 1:
            cout << "Masukkan nama node: ";
            getline(cin, namaNode);
            createNode(&g, namaNode);
            break;

        case 2:
            cout << "Masukkan node asal: ";
            getline(cin, from);
            cout << "Masukkan node tujuan: ";
            getline(cin, to);
            addEdge(&g, from, to);
            break;

        case 3:
            printGraph(&g);
            break;

        case 4:
            cout << "Masukkan nama node root: ";
            getline(cin, rootName);
            TreeNode *tree;
            tree = graphToTree(&g, rootName);
            if (tree) {
                cout << "\n=== TREE DARI ROOT \"" << rootName << "\" ===\n";
                printTree(tree);
            }
            break;
        
        case 5:
            createNode(&g, "A");
            createNode(&g, "B");
            createNode(&g, "C");
            createNode(&g, "D");
            createNode(&g, "E");
            createNode(&g, "F");

            addEdge(&g, "A", "B");
            addEdge(&g, "A", "C");

            addEdge(&g, "B", "C");
            addEdge(&g, "B", "D");
            addEdge(&g, "B", "E");
            
            addEdge(&g, "C", "D");
            addEdge(&g, "C", "E");

            addEdge(&g, "D", "E");
            addEdge(&g, "D", "F");
            
            addEdge(&g, "E", "F");
            break;

        case 6:
            cout << "Program selesai. Terima kasih!\n";
            break;

        default:
            cout << "Pilihan tidak valid!\n";
        }

    } while (pilihan != 6);

    return 0;
}