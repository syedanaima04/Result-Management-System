
#include "CourseHashTable.h"
#include <iostream>
using namespace std;

// Constructor: Set all table positions to NULL.
CourseHashTable::CourseHashTable()
{
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        table[i] = NULL;
    }
}

// Destructor: Delete all nodes to free memory.
CourseHashTable::~CourseHashTable()
{
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        HashNode* current = table[i];

        while (current != NULL)
        {
            HashNode* temp = current;
            current = current->next;
            delete temp;
        }
    }
}

// Calculate the index for a course ID.
int CourseHashTable::hashFunction(int id) const
{
    return id % TABLE_SIZE;
}

// Insert a new course into the hash table.
bool CourseHashTable::insert(Course course)
{
    // Check for invalid or duplicate course.
    if (course.getCourseID() <= 0 ||
        course.getCreditHours() <= 0 ||
        search(course.getCourseID()) != NULL)
    {
        return false;
    }

    // Find the table index.
    int index = hashFunction(course.getCourseID());

    // Create a new node.
    HashNode* newNode = new HashNode(course);

    // Add the node at the beginning of the linked list.
    newNode->next = table[index];
    table[index] = newNode;

    return true;
}

// Search for a course using its ID.
Course* CourseHashTable::search(int id)
{
    if (id <= 0)
    {
        return NULL;
    }

    int index = hashFunction(id);

    HashNode* current = table[index];

    // Search the linked list at this index.
    while (current != NULL)
    {
        if (current->data.getCourseID() == id)
        {
            return &current->data;
        }

        current = current->next;
    }

    return NULL;
}

// Delete a course using its ID.
bool CourseHashTable::remove(int id)
{
    if (id <= 0)
    {
        return false;
    }

    int index = hashFunction(id);

    HashNode* current = table[index];
    HashNode* previous = NULL;

    // Find the course in the linked list.
    while (current != NULL)
    {
        if (current->data.getCourseID() == id)
        {
            // If it is the first node.
            if (previous == NULL)
            {
                table[index] = current->next;
            }
            else
            {
                previous->next = current->next;
            }

            delete current;
            return true;
        }

        previous = current;
        current = current->next;
    }

    return false;
}

// Display all courses.
void CourseHashTable::displayAll()
{
    bool found = false;

    for (int i = 0; i < TABLE_SIZE; i++)
    {
        HashNode* current = table[i];

        while (current != NULL)
        {
            found = true;

            current->data.displayDetails();

            cout << "------------------------" << endl;

            current = current->next;
        }
    }

    if (found == false)
    {
        cout << "No courses are registered." << endl;
    }
}

// Count the total number of courses.
int CourseHashTable::countCourses() const
{
    int count = 0;

    for (int i = 0; i < TABLE_SIZE; i++)
    {
        HashNode* current = table[i];

        while (current != NULL)
        {
            count++;
            current = current->next;
        }
    }

    return count;
}

// Copy all courses into an array.
void CourseHashTable::getAllCourses(
    Course courses[],
    int& index,
    int capacity) const
{
    if (courses == NULL || capacity <= 0)
    {
        return;
    }

    for (int i = 0; i < TABLE_SIZE; i++)
    {
        HashNode* current = table[i];

        while (current != NULL && index < capacity)
        {
            courses[index] = current->data;

            index++;

            current = current->next;
        }
    }
}