#include "queue.h"
#include <stdlib.h>
#include <stdbool.h>

/*
** This function prepares the queue for first-time use by making both
** 'front' and 'rear' NULL.  A queue that has no elements is represented
** with two NULL pointers, which simplifies later checks.
*/
void queue_init(Queue *q)
{
    // Initialize the front and rear pointers to NULL, indicating an empty queue
    q->front = NULL;
    q->rear = NULL;
}

/*
** Enqueue operation –  FIFO insertion.
** 1. Allocate a new node and copy the caller-supplied pointer into it.
** 2. Attach the node to the tail of the list. The special-case where
**    the queue is empty is handled by making the new node both head and
**    tail.  O(1).
*/
void queue_enqueue(Queue *q, void *data)
{
    // Check if the queue pointer is valid
    if (!q)
        return;

    // Allocate memory for a new node
    QueueNode *node = (QueueNode *)malloc(sizeof(QueueNode));
    if (!node)
        return;  // Out-of-memory guard

    // Set the data and next pointer of the new node
    node->data = data;
    node->next = NULL;

    // If queue is not empty, link the new node at the end
    if (q->rear)
    {
        q->rear->next = node;
        q->rear = node;
    }
    else
        q->front = q->rear = node;  // Queue was empty, now one node
}

/*
** Dequeue operation – remove from head.
** Returns NULL if the queue is empty. Otherwise returns the stored
** pointer and frees the node wrapper. O(1).
*/
void *queue_dequeue(Queue *q)
{
    // Check if queue is empty
    if (!q || !q->front)
        return NULL;

    // Save the front node and its data
    QueueNode *node = q->front;
    void *data = node->data;

    // Move front pointer to the next node
    q->front = node->next;

    // If the queue became empty, rear must also be NULL
    if (!q->front)
        q->rear = NULL;

    // Free the dequeued node
    free(node);
    return data;
}

/*
** Simple emptiness predicate used by scheduler & semaphore code.
*/
int queue_is_empty(Queue *q)
{
    // Return true if queue is null or has no front node
    return (q == NULL || q->front == NULL);
}

/*
** Remove an arbitrary element (pointer comparison) from the queue.
** If found, unlinks the node, frees it, and returns the data pointer;
** otherwise returns NULL. O(n).
*/
void *queue_remove(Queue *q, void *data)
{
    // Check if queue is empty
    if (!q || !q->front)
        return NULL;

    // Pointers to traverse and track nodes
    QueueNode *prev = NULL;
    QueueNode *cur  = q->front;

    // Traverse the queue
    while (cur)
    {
        if (cur->data == data)
        {
            void *ret = cur->data;

            if (prev)
                prev->next = cur->next;
            else
                q->front = cur->next;

            if (cur == q->rear)
                q->rear = prev;

            free(cur);
            return ret;
        }

        prev = cur;
        cur  = cur->next;
    }

    return NULL;  // Not found
}

/*
** Destroy the queue by dequeuing every node. The queue only owns the
** wrappers – NOT the user data – so the data itself is *not* freed.
*/
void queue_destroy(Queue *q)
{
    // Check if queue is valid
    if (!q)
        return;

    // Dequeue all nodes
    while (!queue_is_empty(q))
        queue_dequeue(q);
}

