#include "semaphore.h"
#include "thread.h"
#include <stddef.h>  // Including NULL definition

/*
** Classical Dijkstra counting semaphore built on top of the user-level
** thread library above. Negative ‘count’ encodes the number of threads
** that are blocked in waiting_queue.
*/

// Helper function: Remove current thread from the ready list
static void remove_from_ready(Thread *t)
{
    // Get the ready list (a circular list of threads)
    Thread **tailp = thread_get_list();
    Thread *tail   = *tailp;

    // If the list is empty, nothing to remove
    if (!tail)
        return;

    // Traverse the list to find the thread
    Thread *prev = tail;
    while (prev->next != t && prev->next != tail)
        prev = prev->next;

    // If thread not found, do nothing
    if (prev->next != t)
        return;

    // Remove the thread from the list
    prev->next = t->next;

    // If the thread was the last one, update the list
    if (t == *tailp)
        *tailp = (t == prev) ? NULL : prev;
}

// Helper function: Add a thread back to the ready list
static void add_to_ready(Thread *t)
{
    // Get the ready list (a circular list of threads)
    Thread **tailp = thread_get_list();

    // If the list is empty, initialize it
    if (!*tailp)
    {
        *tailp = t;
        t->next = t;  // Circular list
    }
    else
    {
        // Add thread just after the current tail
        t->next = (*tailp)->next;
        (*tailp)->next = t;
        *tailp = t;  // Update the tail pointer
    }
}

// Initialize the semaphore with a specified value
void sem_init(Semaphore *sem, int value)
{
    sem->count = value;            // Set the initial value
    queue_init(&sem->waiting_queue); // Initialize the waiting queue
}

// Wait (P) operation on the semaphore
void sem_wait(Semaphore *sem)
{
    preempt_disable();  // Disable preemption (atomic section)

    sem->count--;  // Decrement the semaphore count

    // If the count is negative, block the thread
    if (sem->count < 0)
    {
        Thread *self = thread_self();
        queue_enqueue(&sem->waiting_queue, self); // Add to wait queue
        remove_from_ready(self);  // Remove from ready list
        thread_schedule();        // Switch to another runnable thread
    }

    preempt_enable();  // Re-enable preemption
}

// Signal (V) operation on the semaphore
void sem_post(Semaphore *sem)
{
    preempt_disable();  // Disable preemption

    sem->count++;  // Increment the semaphore count

    // If there are waiting threads, unblock one
    if (sem->count <= 0)
    {
        Thread *t = (Thread *)queue_dequeue(&sem->waiting_queue);
        if (t)
            add_to_ready(t);  // Add it back to ready list
    }

    preempt_enable();  // Re-enable preemption
}

// Destroy the semaphore, clearing the waiting queue
void sem_destroy(Semaphore *sem)
{
    queue_destroy(&sem->waiting_queue); // Free all waiting threads
}
