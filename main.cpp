#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

struct Process
{
    int id_number;
    double time_length;
    Process(int id_, double time_length_)
    {
        id_number = id_;
        time_length = time_length_;
    }
    Process() {};
};
// my own quick sort algorithm
void swap(Process &left, Process &right)
{
    Process temporary = left; // literally just swaping one with another
    left = right;
    right = temporary;
}
int what_is_bigger_and_whats_not(Process *tasks, int beggining, int finish, bool descending)
{
    Process theChosenOne = tasks[finish];
    int i = beggining - 1;
    for (int j = beggining; j < finish; j++)
    {

        bool should_we_swap = false;

        if (descending && tasks[j].time_length > theChosenOne.time_length)
        {
            should_we_swap = true;
        }
        else if (!descending && tasks[j].time_length < theChosenOne.time_length)
        {
            should_we_swap = true;
        }
        else if (tasks[j].time_length == theChosenOne.time_length && tasks[j].id_number < theChosenOne.id_number)
        {
            should_we_swap = true;
        }
        if (should_we_swap)
        {
            i++;
            swap(tasks[i], tasks[j]);
        }
    }
    swap(tasks[i + 1], tasks[finish]);
    return i + 1;
}
void sorting(Process *tasks, int beggining, int finish, bool descending)
{ // descending = malejąco
    if (beggining < finish)
    {
        int theChosenOne_index = what_is_bigger_and_whats_not(tasks, beggining, finish, descending);
        sorting(tasks, beggining, theChosenOne_index - 1, descending);
        sorting(tasks, theChosenOne_index + 1, finish, descending);
    }
}

class MyOwnVector
{
private:
    Process *tasks;
    int size;
    int capacity;

public:
    MyOwnVector()
    {
        size = 0;
        capacity = 2;
        tasks = new Process[capacity]; // we allocate a whole array of memory
    }
    void insert_task(int index, Process inserted_process)
    {
        if (size == capacity)
        { // if our vector is already full, we have to allocate more memory for a new task
            int newCapacity = capacity * 2;
            Process *newPointer = new Process[newCapacity]; // we create a new array with bigger capacity
            for (int i = 0; i < size; i++)
            {
                newPointer[i] = tasks[i]; // we take everything from the old (too small) array into our new bigger one
            }
            delete[] tasks;         // we delete the old array
            tasks = newPointer;     // now our new array can take the name of the old one
            capacity = newCapacity; // and our new capacity can take the name of the old one
        }
        for (int i = size; i > index; i--)
        {
            tasks[i] = tasks[i - 1];
        }
        tasks[index] = inserted_process;
        size++;
    }
    void remove_task(int index)
    {
        for (int i = 0; i < size; i++)
        {
            if (tasks[i].id_number == index)
            { // if we found the right task with the right id
                for (int j = i; j < size - 1; j++)
                {
                    tasks[j] = tasks[j + 1]; // we move all of the tasks on its right side to the left,
                    // so the task we want to delete is being overwritten
                }
                size--;
                break; // just in case, we already found what we wanted and deleted it so our job is done here
            }
        }
    }
    ~MyOwnVector()
    {
        delete[] tasks; // so here we neew [] to delete the whole array of memory
    }
};