#ifndef DLISTIMPL_H
#define DLISTIMPL_H

#include "Dlist.h"
//#include <iostream>
//using namespace std;

template<class T> bool Dlist<T>::isEmpty() const {
    //cout << "isEmpty called." << endl;
    //cout << "isEmpty success. It returns: " << (first == nullptr or last == nullptr) << endl;
    return (first == nullptr or last == nullptr);
}

template<class T> void Dlist<T>::insertFront(T *op) {
    //cout << "insertFront called." << endl;
    node *np = new node;
    np->prev = nullptr;
    np->op = op;
    if (isEmpty()) { np->next = nullptr; first = last = np; }
    else {
        first->prev = np;
        np->next = first;
        first = np;
    }
    //cout << "insertFront success." << endl;
}

template<class T> void Dlist<T>::insertBack(T *op) {
    //cout << "insertBack called." << endl;
    node *np = new node;
    np->next = nullptr;
    np->op = op;
    if (isEmpty()) { np->prev = nullptr; first = last = np; }
    else {
        last->next = np;
        np->prev = last;
        last = np;
    }
    //cout << "insertBack success." << endl;
}

template<class T> T* Dlist<T>::removeFront() {
    //cout << "removeFront called." << endl;
    node *victim = first;
    if (isEmpty()) {
        EmptyList e;
        throw e;
    }
    T *result = victim->op;
    if (first == last) {
        first = nullptr;
        last = nullptr;
        victim->op = nullptr;
        delete victim;
    } else {
        first = victim->next;
        victim->op = nullptr;
        delete victim;
        first->prev = nullptr;
    }
    //cout << "removeFront success." << endl;
    return result;
}

template<class T> T* Dlist<T>::removeBack() {
    //cout << "removeBack called." << endl;
    node *victim = last;
    if(isEmpty()) {
        EmptyList e;
        throw e;
    }
    T* result = victim->op;
    if (first == last) {
        first = nullptr;
        last = nullptr;
        victim->op = nullptr;
        delete victim;
    } else {
        last = victim->prev;
        victim->op = nullptr;
        delete victim;
        last->next = nullptr;
    }
    //cout << "removeBack success." << endl;
    return result;
}

template<class T> Dlist<T>::Dlist() {
    //cout << "Dlist called." << endl;
    first = nullptr;
    last = nullptr;
    //cout << "Dlist success." << endl;
}

template<class T> void Dlist<T>::copyAll(const Dlist<T> &l) {
    //cout << "copyAll called." << endl;
    if (!l.first) return;
    first = last = nullptr;
    node* current = l.first;
    while (current) {
        insertBack(current->op);
        current = current->next;
    }
    //cout << "copyAll success." << endl;
}

template<class T> Dlist<T>::Dlist(const Dlist<T> &l) {
    //cout << "Dlist(l) called." << endl;
    copyAll(l);
    //cout << "Dlist(l) success." << endl;
}

template<class T> Dlist<T>& Dlist<T>::operator=(const Dlist<T> &l) {
    //cout << "= called." << endl;
    if (this != &l) {
        removeAll();
        copyAll(l);
    }
    //cout << "= success." << endl;
    return *this;
}

template<class T> void Dlist<T>::removeAll() {
    //cout << "removeAll called." << endl;
    while (!isEmpty()){ removeBack(); }
    //cout << "removeAll success." << endl;
}

template<class T> Dlist<T>::~Dlist() {
    //cout << "~Dlist called." << endl;
    removeAll();
    //cout << "~Dlist success." << endl;
}

#endif //DLISTIMPL_H
