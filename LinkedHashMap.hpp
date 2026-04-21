// Created for Problem 082 - Linked Hash Map
#ifndef FINAL_SRC_HPP
#define FINAL_SRC_HPP

#include <string>
#include <vector>
#include <cstdio>
using namespace std;

class LinkedHashMap;
struct Node{
    Node* next;
    Node* timePre;
    Node* timeNext;

    int key;
    string value;
    Node(): next(NULL), timePre(NULL), timeNext(NULL), key(0), value() {}
};

struct Data{
    int key;
    string value;
};

vector<Data> traverseByTime(const LinkedHashMap& obj);
vector<Data> traverseByIndex(const LinkedHashMap& obj);

class LinkedHashMap{
public:
    int len;
    Node** array;
    Node* beg;
    Node* current;
    vector<Data> (*forEachMethod)(const LinkedHashMap&);

    LinkedHashMap(int _len_, bool forEachByTime){
        len = _len_;
        beg = new Node();
        current = beg;
        array = new Node*[len];
        for(int i=0;i<len;i++) array[i] = NULL;
        if(forEachByTime) forEachMethod = traverseByTime; else forEachMethod = traverseByIndex;
    }

    ~LinkedHashMap(){
        // Delete all nodes in time order list
        Node* p = beg->timeNext;
        while(p != NULL){
            Node* nxt = p->timeNext;
            delete p;
            p = nxt;
        }
        delete beg;
        delete [] array;
        beg = NULL; current = NULL; array = NULL; len = 0;
    }

    void insert(int key, string value){
        if(key < 0 || key >= len) return;
        Node* node = new Node();
        node->key = key;
        node->value = value;
        // insert to head of bucket list
        node->next = array[key];
        array[key] = node;
        // append to tail of time list
        current->timeNext = node;
        node->timePre = current;
        current = node;
    }

    void remove(int key, string value){
        if(key < 0 || key >= len) return;
        Node* prev = NULL;
        Node* p = array[key];
        while(p != NULL){
            if(p->value == value){
                // unlink from bucket list
                if(prev == NULL) array[key] = p->next; else prev->next = p->next;
                // unlink from time list in O(1)
                Node* tp = p->timePre;
                Node* tn = p->timeNext;
                if(tp != NULL) tp->timeNext = tn;
                if(tn != NULL) tn->timePre = tp;
                if(p == current) current = tp; // move tail backward if needed
                // delete node
                delete p;
                return; // remove only the first matched
            }
            prev = p;
            p = p->next;
        }
    }

    vector<string> ask(int key) const{
        vector<string> res;
        if(key < 0 || key >= len) return res;
        Node* p = array[key];
        while(p != NULL){
            res.push_back(p->value);
            p = p->next;
        }
        return res;
    }

    vector<Data> forEach() const{
        return forEachMethod(*this);
    }
};

vector<Data> traverseByTime(const LinkedHashMap& obj){
    vector<Data> out;
    Node* p = obj.beg->timeNext;
    while(p != NULL){
        Data d; d.key = p->key; d.value = p->value;
        out.push_back(d);
        p = p->timeNext;
    }
    return out;
}

vector<Data> traverseByIndex(const LinkedHashMap& obj){
    vector<Data> out;
    for(int i=0;i<obj.len;i++){
        Node* p = obj.array[i];
        while(p != NULL){
            Data d; d.key = p->key; d.value = p->value;
            out.push_back(d);
            p = p->next;
        }
    }
    return out;
}

#endif // FINAL_SRC_HPP
