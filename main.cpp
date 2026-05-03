#include <iostream>
#include <cstdio>
#include <ctime>
using namespace std;
#define tolerance_margin 0.000001
// in my code i use saying array and vector in the comments, because everything works on arrays, but
// i wrote the class vector to handle working on arrays

struct Process
{
    int id_number;
    double time_length;
    bool is_completed;
    Process(int id_, double time_length_, bool completed = true)
    {
        id_number = id_;
        time_length = time_length_;
        is_completed = completed;
    }
    Process()
    {
        id_number = 0;
        time_length = 0;
        is_completed = true;
    }
};

// quick sort algorithm
void swap(Process &left, Process &right)
{
    Process temporary = left; // literally just swaping one with another
    left = right;
    right = temporary;
}
int what_is_bigger_and_whats_not(Process *tasks, int beggining, int finish, bool descending) // that function will put our chosen one in the middle of the array
{
    Process theChosenOne = tasks[finish];    // our chosen one is the last task in the array
    int i = beggining - 1;                   // i is the element before the start of the array
    for (int j = beggining; j < finish; j++) // j is the first element of the array
    {
        // should_we_swap tells us if we should pull tasks[j] to the beggining of the array
        bool should_we_swap = false;
        // descending = malejąco
        if (descending && tasks[j].time_length > theChosenOne.time_length)
        {
            should_we_swap = true;
        }
        else if (!descending && tasks[j].time_length < theChosenOne.time_length)
        {
            should_we_swap = true;
        }
        else if (tasks[j].time_length == theChosenOne.time_length)
        {
            if (descending && tasks[j].id_number > theChosenOne.id_number)
            // if its descending then the bigger one should goes first
            {
                should_we_swap = true;
            }
            else if (!descending && tasks[j].id_number < theChosenOne.id_number)
            {
                // if its non descending then the smaller should go first
                should_we_swap = true;
            }
        }
        // generally, if tasks[j] should be at the beggining of the array, it will be, because
        // we are swapping tasks[j] with tasks[i], so we do move them to the beggiging of the array
        if (should_we_swap)
        {
            i++;
            swap(tasks[i], tasks[j]);
        }
    }
    // we do that till we reach the last task in the array, then we put it in the right place,
    //  so in the middle of the array (at index i+1)
    swap(tasks[i + 1], tasks[finish]);
    return i + 1; // thats why we return i+1, cause thats the place where our chosen one is now
}
void sorting(Process *tasks, int beggining, int finish, bool descending)
{
    if (beggining < finish)
    {
        int middle_index = beggining + (finish - beggining) / 2; // we are saving time here, because we are using quick sort algorithm, the first part of sorting porcess
        swap(tasks[middle_index], tasks[finish]);                // is taking our chosen one and placing it in the middle of the array, and that is exactly what we are doing here
        // instead of running what is bigger and what is not for the chosen one, we are just swaping it with the middle task of the array(doesnt really have to be in the middle)

        int theChosenOne_index = what_is_bigger_and_whats_not(tasks, beggining, finish, descending);
        // we end up with the chosen one in the middle, on its left there are shorter tasks(or longer if we are descending way)
        // and on its right side there are longer tasks(or shorter if we are sorting descending way)
        sorting(tasks, beggining, theChosenOne_index - 1, descending); // now we sort our left side
        sorting(tasks, theChosenOne_index + 1, finish, descending);    // and our right side
    }
    // it goes on and on, in the end we have a sorted array
}

// we cannot use vector library so i wrote my own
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
    int GetSize() const
    {
        return size;
    }
    Process GetTask(int index) const
    {
        return tasks[index];
    }
    void insert_task(int index, const Process &inserted_process)
    {
        if (size == capacity)
        { // if our vector is already full, we have to allocate more memory for a new task
            int newCapacity = capacity * 2;
            Process *newPointer = new Process[newCapacity]; // we create a new array with bigger capacity
            for (int i = 0; i < size; i++)
            {
                newPointer[i] = tasks[i]; // we take everything from the old (too small) array into our new bigger one
            }
            delete[] tasks;     // we delete the old array
            tasks = newPointer; // now our new array can take the name of the old one
            //(tasks pointer now points to the new bigger array)
            capacity = newCapacity; // and our new capacity can take the name of the old one
        }
        for (int i = size; i > index; i--) // we go from the end of the array
        {
            tasks[i] = tasks[i - 1]; // we move tasks to the right
        }
        tasks[index] = inserted_process; // and insert the process in the right place
        size++;
    }
    void remove_task(int index)
    {
        for (int i = 0; i < size; i++)
        {
            if (tasks[i].id_number == index)
            {                                      // if we found the right task with the right id
                for (int j = i; j < size - 1; j++) // here from the index
                {
                    tasks[j] = tasks[j + 1]; // we move all of the tasks on its right side to the left,
                    // so the task we want to delete(tasks[i]) is being overwritten
                }
                size--;
                break; // just in case, we already found what we wanted and deleted it so our job is done here
            }
        }
    }
    ~MyOwnVector()
    {
        delete[] tasks; // here we need [] to delete the whole array of memory
    }
};
struct Machine
{
    MyOwnVector assigned_tasks;
    double current_queue = 0; // sum of time_length of all tasks assigned
    Machine()
    {
        current_queue = 0;
    }
};
// printing schedule
void calculating_and_printing_Cmax_sigmaC(Machine *machines, int amount_of_machines)
{
    double Cmax = 0;   // final execution ending time on one machine
    double sigmaC = 0; // sum of all singular tasks finish times

    for (int i = 0; i < amount_of_machines; i++)
    {
        // finding Cmax among our machines
        if (machines[i].current_queue > Cmax)
        {
            Cmax = machines[i].current_queue;
        }
        // counting of sigmaC
        double current_time_on_that_machine = 0;
        for (int j = 0; j < machines[i].assigned_tasks.GetSize(); j++)
        {
            // we look at every task on machine[i], one by one
            Process current_task = machines[i].assigned_tasks.GetTask(j);
            current_time_on_that_machine += current_task.time_length; // we sum tasks lengths

            if (current_task.is_completed)
            {                                           // and increase sigmaC
                sigmaC += current_time_on_that_machine; // VERY IMPORTANT
                // here we add all times of all of the tasks from specific machine
                // BUT ONLY IF that task is completed
            }
        }
    }
    printf("Cmax: %g\nsigmaC: %g\n", Cmax, sigmaC);
}
void print_machines_schedule(Machine *machines, int amount_of_machines)
{
    for (int i = 0; i < amount_of_machines; i++)
    {
        printf("M%d:", i + 1); // plus one so that we dont have M0: in the output, that would be weird

        double current_time_on_that_machine = 0;
        for (int j = 0; j < machines[i].assigned_tasks.GetSize(); j++)
        {
            // wee look at the amount of tasks in queue
            Process current_task = machines[i].assigned_tasks.GetTask(j);
            current_time_on_that_machine += current_task.time_length;

            if (current_task.is_completed)
            {
                // we go like that through every task, so current time on that machine
                // for every task is equal to its time of execution on that machine
                printf("( C%d = %g )", current_task.id_number, current_time_on_that_machine);
            }
            else
            {
                printf("( P%d = %g )", current_task.id_number, current_time_on_that_machine);
            }
        }
        printf("\n");
    }
}
void cout_schedule(Machine *machines, int amount_of_machines)
{
    calculating_and_printing_Cmax_sigmaC(machines, amount_of_machines);
    // cout of tasks assigned to machines
    print_machines_schedule(machines, amount_of_machines);
}

void assign_task_to_machine(Machine &machine, Process task)
{
    // we add time of the task to machines queue(time of all tasks on that machine)
    machine.current_queue += task.time_length;
    // we put the task physically in the array
    int index = machine.assigned_tasks.GetSize();
    machine.assigned_tasks.insert_task(index, task);
}
int find_fastest_machine(Machine *machines, int amount_of_machines)
{
    // looking for the machine with the shortest queue
    // in the first round of assigning tasks to the machines we just assign them one by one, but
    // in the second round, we look for the machine that has the shortest queue, like
    // in the grocery shop, when there are two checkouts, one has a klient with a full basket, and
    // the other one's client is just buing a bottle of water, we will go
    // to the second one
    int fastest_machine = 0;
    for (int j = 1; j < amount_of_machines; j++)
    {
        if (machines[j].current_queue < machines[fastest_machine].current_queue)
        {
            fastest_machine = j;
        }
    }
    return fastest_machine;
}
void distribute_tasks_among_machines(Process *task_local_copy, int size, int amount_of_machines)
{
    Machine *machines = new Machine[amount_of_machines];
    for (int i = 0; i < size; i++)
    {
        int fastest_machine = find_fastest_machine(machines, amount_of_machines);
        assign_task_to_machine(machines[fastest_machine], task_local_copy[i]);
    }
    cout_schedule(machines, amount_of_machines);
    delete[] machines;
}
Process *creating_local_copy_of_mainVector(MyOwnVector &vector, int size)
{
    Process *array = new Process[size];
    for (int i = 0; i < size; i++)
    {
        array[i] = vector.GetTask(i);
    }
    return array;
}
// algorithms
void B(MyOwnVector &vector, int amount_of_machines)
{ // we assign tasks by finding the fastest machine, without sorting the vector
    int size = vector.GetSize();
    if (size == 0)
    {
        cout << "No tasks in the vector" << endl;
        return;
    }
    // sorting process
    Process *tasks_local_copy = creating_local_copy_of_mainVector(vector, size);
    distribute_tasks_among_machines(tasks_local_copy, size, amount_of_machines);
    delete[] tasks_local_copy;
}
void LPT(MyOwnVector &vector, int amount_of_machines, Process *&sorted_tasks_copy, bool &vector_changed)
{ // we sort the vector in a descending way, so we assign tasks starting from the longest one
    int size = vector.GetSize();
    if (size == 0)
    {
        cout << "No tasks in the vector" << endl;
        return;
    }
    // sorting process
    if (vector_changed)
    {
        delete[] sorted_tasks_copy;
        sorted_tasks_copy = creating_local_copy_of_mainVector(vector, size);
        sorting(sorted_tasks_copy, 0, size - 1, true);
        vector_changed = false;
    }
    distribute_tasks_among_machines(sorted_tasks_copy, size, amount_of_machines);
}
void SPT(MyOwnVector &vector, int amount_of_machines, Process *&sorted_tasks_copy, bool &vector_changed)
{ // we sort the vector in a non descending way, we start assigning from the shortest ones, but:
    // STOS wants us to assign the tasks starting from the longest ones - meaning: tasks are assigned to those machines
    //  to which they would have been assigned if we would start assigning tasks starting from the longest ones
    //  but also the shortest ones are the tasks that should be executed first
    // so we have to calculate which tasks should be assigned to which machine
    // we use modulo to do that, example: 1%3=2; 2%3=1; 3%3=0 etc.
    int size = vector.GetSize();
    if (size == 0)
    {
        cout << "No tasks in the vector" << endl;
        return;
    }
    if (vector_changed)
    {
        delete[] sorted_tasks_copy;
        sorted_tasks_copy = creating_local_copy_of_mainVector(vector, size);
        sorting(sorted_tasks_copy, 0, size - 1, false);
        vector_changed = false;
    }

    // preparing the machines
    Machine *machines = new Machine[amount_of_machines];
    // here we get to the spt paradox
    for (int i = 0; i < size; i++)
    { // here goes our magic modulo
        int target_machine = (size - 1 - i) % amount_of_machines;
        assign_task_to_machine(machines[target_machine], sorted_tasks_copy[i]);
    }
    cout_schedule(machines, amount_of_machines);
    delete[] machines;
}

double calculate_C_opt(MyOwnVector &vector, int amount_of_machines)
{ // calculating the optimal time for all of the machines to finish work,
    // we try to assign tasks in such a way that all of the machines will finish more or less at the same time
    double sum_times_of_all_tasks = 0;
    double the_longest_tasks_length = 0;
    for (int i = 0; i < vector.GetSize(); i++)
    {
        sum_times_of_all_tasks += vector.GetTask(i).time_length;
        double that_tasks_length = vector.GetTask(i).time_length;
        if (that_tasks_length > the_longest_tasks_length)
        {
            the_longest_tasks_length = that_tasks_length;
        }
    }
    // we needed to calculate the sum and find the longest task because
    // the formula for C_opt is max((sum/amount of machines), the longest task)
    // now we will calculate C_opt
    double sum_dividedBy_machines = sum_times_of_all_tasks / amount_of_machines;
    if (sum_dividedBy_machines > the_longest_tasks_length)
    {
        return sum_dividedBy_machines;
    }
    else
    {
        return the_longest_tasks_length;
    }
}
void split_and_assign_task_to_next_machine(Machine *machines, int &current_machine, Process &current_task, double &time_left_on_machine, double C_opt)
{
    // filling up the current machine to its limits
    Process part_in = current_task;
    part_in.time_length = time_left_on_machine; // part of the task that will fit on that machine
    part_in.is_completed = true;                // for the right output, tasks were being marked as done before their part_in was done
    assign_task_to_machine(machines[current_machine], part_in);
    // moving to the next machine
    double remaining_time_of_the_task = current_task.time_length - part_in.time_length;
    current_machine++;
    time_left_on_machine = C_opt; // time left of the machine to which we are putting the rest of the task will be the same as c_opt
    // placing the rest of the task on the next machine
    Process part_adopted = current_task;
    part_adopted.time_length = remaining_time_of_the_task;
    part_adopted.is_completed = false;

    assign_task_to_machine(machines[current_machine], part_adopted);
    time_left_on_machine -= part_adopted.time_length;
}
void M(MyOwnVector &vector, int amount_of_machines)
{ // that algorithm is for reaching C_opt, and for cutting tasks, in case if the task wont fully fit on the machine
    double C_opt = calculate_C_opt(vector, amount_of_machines);
    // now we have our optimal Cmax, we have to take care of the tasks on the machines
    Machine *machines = new Machine[amount_of_machines];
    int current_machine = 0;
    double time_left_on_machine = C_opt;

    for (int i = 0; i < vector.GetSize(); i++)
    {
        Process current_task = vector.GetTask(i); // we go through every task(on our main vector)
        // if the task will fit on that machine
        if (current_task.time_length <= time_left_on_machine + tolerance_margin)
        {
            // we mark the task as done
            current_task.is_completed = true;
            // we add that tasks's length to the machine
            assign_task_to_machine(machines[current_machine], current_task);
            // we reduce the time left for that machine to reach C_opt
            time_left_on_machine -= current_task.time_length;

            // VERY IMPORTANT  if the machine will run out of time, it will reach C_opt
            // we move to the next machine
            if (time_left_on_machine <= tolerance_margin && current_machine < amount_of_machines - 1) //-1 because the array indexes starts at 0
            {
                current_machine++;
                time_left_on_machine = C_opt;
            }
        }
        else
        { // if we are here, that means that we have to move part of
          // our task to the next machine, so we have to devide our task in two parts for that
            split_and_assign_task_to_next_machine(machines, current_machine, current_task, time_left_on_machine, C_opt);
        }
    }
    cout_schedule(machines, amount_of_machines);
    delete[] machines;
}

void help_for_A(MyOwnVector &vector, int amount_of_machines, int current_task_index, double *machine_loads, double &best_Cmax)
{ // recurent function, checks every single possibility of assigning tasks, and finds the best, the fastest way
    if (current_task_index == vector.GetSize())
    {
        double current_said_Cmax = 0.0;
        for (int i = 0; i < amount_of_machines; i++)
        {
            if (machine_loads[i] > current_said_Cmax) // we compare the time of one machine because the time when all machines
            // finish working is the same time when the last machine stops working
            // so that machine had the longest queue
            {
                current_said_Cmax = machine_loads[i];
            }
        }
        if (current_said_Cmax < best_Cmax)
        {
            best_Cmax = current_said_Cmax; // we try to find the smallest Cmax of course, that why we check if its lower than so far best Cmax
        }
        return;
    }
    // if we didnt go inside that if, then we didnt finish creating a schedule for machines, we have to decide where we should put our task
    double task_time = vector.GetTask(current_task_index).time_length;
    for (int i = 0; i < amount_of_machines; i++)
    {                                                                                             // those 3 lines actually check all of the options for assigning tasks to the machines
        machine_loads[i] += task_time;                                                            // put the task on machine i
        help_for_A(vector, amount_of_machines, current_task_index + 1, machine_loads, best_Cmax); // go deeper to see all the options
        machine_loads[i] -= task_time;                                                            // remove task from machine to check the next machine
    }
}
void A(MyOwnVector &vector, int amount_of_machines)
{                                                            // that function is for finding the fastest Cmax possible(assign tasks in such way that the machines will finish tasks the fastest)
    double *machines_loads = new double[amount_of_machines]; // we create an array which will have queues of all our machines
    for (int i = 0; i < amount_of_machines; i++)
    {
        machines_loads[i] = 0; // at the beggining we assign 0 to all of them
    }
    double best_Cmax = 0.0;
    // we calculate the absolute worst (the longest) Cmax possible
    for (int i = 0; i < vector.GetSize(); i++)
    { // that is the sum of all tasks lengths
        best_Cmax += vector.GetTask(i).time_length;
    }
    help_for_A(vector, amount_of_machines, 0, machines_loads, best_Cmax); // that zero is for the index of the task, we start with the very first task in out main vector
    printf("Copt: %g\n", best_Cmax);
    delete[] machines_loads;
}

void handle_task_addition_command(MyOwnVector &main_vector, int &task_counter, bool &lpt_vector_changed, bool &spt_vector_changed)
{
    int index_to_insert;
    double time_length;
    cin >> index_to_insert >> time_length;
    task_counter++;
    Process new_process(task_counter, time_length);            // task counter is its ID
    main_vector.insert_task(index_to_insert - 1, new_process); //-1 because the array is indexed from 0
    lpt_vector_changed = true;                                 // we mark that the array was changed
    spt_vector_changed = true;
}
void handle_task_removal_command(MyOwnVector &main_vector, bool &lpt_vector_changed, bool &spt_vector_changed)
{
    int id_to_remove;
    cin >> id_to_remove;
    main_vector.remove_task(id_to_remove);
    lpt_vector_changed = true; // we mark that the array was changed
    spt_vector_changed = true;
}
void handle_algorithms_commands(char command, MyOwnVector &main_vector, Process *&lpt_sorted_tasks, Process *&spt_sorted_tasks, bool &lpt_vector_changed, bool &spt_vector_changed)
{
    int machines_count;
    cin >> machines_count;
    switch (command)
    {
    case 'L':
        LPT(main_vector, machines_count, lpt_sorted_tasks, lpt_vector_changed);
        break;
    case 'S':
        SPT(main_vector, machines_count, spt_sorted_tasks, spt_vector_changed);
        break;
    case 'B':
        B(main_vector, machines_count);
        break;
    case 'M':
        M(main_vector, machines_count);
        break;
    case 'A':
        A(main_vector, machines_count);
        break;
    }
}
void handle_commands(MyOwnVector &main_vector, int initial_task_amount)
{
    char command;
    int task_counter = initial_task_amount;
    Process *lpt_sorted_tasks = nullptr; // we will remember the last version of sorted array of tasks for lpt and spt
    Process *spt_sorted_tasks = nullptr;
    bool lpt_vector_changed = true;
    bool spt_vector_changed = true;

    while (cin >> command)
    {
        switch (command)
        {
        case '+':
        {
            handle_task_addition_command(main_vector, task_counter, lpt_vector_changed, spt_vector_changed);
            break;
        }
        case '-':
        {
            handle_task_removal_command(main_vector, lpt_vector_changed, spt_vector_changed);
            break;
        }
        case 'L':
        case 'B':
        case 'S':
        case 'A':
        case 'M':
        {
            handle_algorithms_commands(command, main_vector, lpt_sorted_tasks, spt_sorted_tasks, lpt_vector_changed, spt_vector_changed);
            break;
        }
        default:
        {
            break;
        }
        }
    }
    delete[] lpt_sorted_tasks;
    delete[] spt_sorted_tasks;
}
int main()
{ // faster input output operations
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    MyOwnVector main_vector;
    int initial_task_amount;
    if (!(cin >> initial_task_amount))
    {
        return 0;
    }

    for (int i = 0; i < initial_task_amount; i++)
    {
        double time_length;
        cin >> time_length;
        // Id is x+1 (where x is our current size of the vector), ID is indexed from 1, but is inserted to the vector at index 0
        Process new_process(main_vector.GetSize() + 1, time_length);
        main_vector.insert_task(main_vector.GetSize(), new_process);
    }
    handle_commands(main_vector, initial_task_amount);
    return 0;
}
