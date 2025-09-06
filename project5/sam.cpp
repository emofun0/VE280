#include <algorithm>
#include <iostream>
#include <string>
#include "Dlist.h"
#include "Instr.h"

using namespace std;

void read(istream &is, Dlist<int> &stack, Dlist<Instr> &queue, int *memory) {
    int stackLen, queueLen, tempInt; Instr tempInstr{};
    is >> stackLen >> queueLen;
    for (int i = 0; i < stackLen; i++) { //read stack
        is >> tempInt;
        auto *newInt = new int(tempInt);
        stack.insertBack(newInt);
    }
    for (int j = 0; j < queueLen; j++) { //read queue
        is >> tempInstr;
        auto *newInstr = new Instr(tempInstr);
        queue.insertBack(newInstr);
    }
    for (int k = 0; k < 16; k++) { //read memory
        is >> memory[k];
    }
}

/*template<class T> int countLen(const Dlist<T> &l) {
    Dlist<T> tempList = l;
    int cnt = 0;
    while (!tempList.isEmpty()) {
        tempList.removeFront();
        cnt++;
    }
    return cnt;
}*/

void write(ostream &os, Dlist<int> &stack, Dlist<Instr> &queue, int *memory, bool omitQueue) {
    os << stack << endl;
    if (!omitQueue) { os << queue << endl; }
    for (int k = 0; k < 16; k++) {
        os << memory[k] << ' ';
    }
    os << endl;
}

void ADD(Dlist<int> &stack) {
    int *num1 = stack.removeBack();
    int *num2 = stack.removeBack();
    int *result = new int(*num1 + *num2);
    stack.insertBack(result);
    delete num1;
    delete num2;
}

void NOR(Dlist<int> &stack) {
    int *num1 = stack.removeBack();
    int *num2 = stack.removeBack();
    int *result = new int(~(*num1 | *num2));
    stack.insertBack(result);
    delete num1;
    delete num2;
}

void IFZ(Dlist<int> &stack, int parameter, Dlist<Instr> &queue) {
    int *num1 = stack.removeBack();
    if (*num1 == 0) {
        for (int i = 0; i < parameter; i++) {
            queue.removeFront();
        }
    } else {
        return;
    }
    delete num1;
}

void LOAD(Dlist<int> &stack, const int *memory) {
    int *address = stack.removeBack();
    auto *value = new int(memory[*address]);
    stack.insertBack(value);
    delete address;
}

void STORE(Dlist<int> &stack, int *memory) {
    int *address = stack.removeBack();
    int *value = stack.removeBack();
    memory[*address] = *value;
    delete address;
    delete value;
}

bool execute(bool output, Dlist<int> &stack, Dlist<Instr> &queue, int *memory) { //return 1: can continue. return 0: HALT.
    auto *currentInstr = queue.removeFront();
    if (output == 1) { cout << *currentInstr << endl; }
    int *newInt = new int(currentInstr->parameter);
    bool notEnd = true;
    switch (currentInstr->name) {
        case InstrName::ADD: 
            ADD(stack);
            break;
        case InstrName::NOR: 
            NOR(stack);
            break;
        case InstrName::IFZ:
            IFZ(stack, currentInstr->parameter, queue);
            break;
        case InstrName::HALT:
            notEnd = false;
            break;
        case InstrName::LOAD:
            LOAD(stack, memory);
            break;
        case InstrName::STORE:
            STORE(stack, memory);
            break;
        case InstrName::POP:
            stack.removeBack();
            break;
        case InstrName::PUSHI:
            stack.insertBack(newInt);
            delete currentInstr;
            return true;
        case InstrName::NOOP:
            break;
    }
    delete currentInstr;
    delete newInt;
    return notEnd;
}

template<class T> void clear(Dlist<T> &l) {
    while (!l.isEmpty()) {
        auto *temp = l.removeBack();
        delete temp;
    }
}

int main(int argc, char *argv[])
{
    Dlist<int> stack;
    Dlist<Instr> queue;
    int memory[16];

    read(cin, stack, queue, memory);
    if (argc == 1) { //normal mode
        while (execute(true, stack, queue, memory)) {
            write(cout, stack, queue, memory, false);
        }
        write(cout, stack, queue, memory, false);
        clear(stack); clear(queue);
        return 0;

    } else if (argc == 2 and argv[1][0] == '-' and argv[1][1] == 's') { //omit intermediate outputs
        while (execute(false, stack, queue, memory)) {}
        write(cout, stack, queue, memory, true);
        clear(stack); clear(queue);
        return 0;

    } else { //undefined
        return -1;
    }
}
