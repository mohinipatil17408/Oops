#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
};

Node* head = NULL;

// Insert node at end
void insert(int value) {
    Node* newNode = new Node();
    newNode->data = value;
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    } 
    else {
        Node* temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

// Delete node from beginning
void deleteNode() {
    if (head == NULL) {
        cout << "List is empty\n";
    } 
    else {
        Node* temp = head;
        head = head->next;
        delete temp;
        cout << "Node deleted\n";
    }
}

// Display linked list
void display() {
    Node* temp = head;

    if (head == NULL) {
        cout << "List is empty\n";
        return;
    }

    while (temp != NULL) {
        cout << temp->data << " -> ";
        temp = temp->next;
    }

    cout << "NULL\n";
}

int main() {
    insert(10);
    insert(20);
    insert(30);

    cout << "Linked List: ";
    display();

    deleteNode();

    cout << "After deletion: ";
    display();

    return 0;
}