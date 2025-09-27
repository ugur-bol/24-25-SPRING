#include "thread.h"
#include <stdlib.h>
#include <signal.h>
#include <sys/time.h>
#include <string.h>
#include <stdint.h>

#define THREAD_STACK_SIZE (8 * 1024 * 1024)  // Stack size for each thread (8 MB)

/*
** Design notes
** ------------
** • Threads live in a circular singly-linked list (tail pointer = thread_list).
** • current_thread always points to the context that is *currently* running.
** • Main thread is registered lazily by thread_init() and joins the same list.
** • ITIMER_REAL + SIGALRM → 10 ms pre-emptive tick; handler calls thread_yield()
**   unless preempt_disable() has been requested (critical sections).
*/

// Global thread list (circular linked list)
static Thread *thread_list = NULL;   // Tail of ready list
static Thread *current_thread = NULL; // Running thread
static volatile bool preempt = true;  // Global preemption flag

// Add a thread to the circular list
static void list_add(Thread *t)
{
    if (!thread_list)
    {
        thread_list = t;
        t->next = t;  // Circular list (one node)
    }
    else
    {
        t->next = thread_list->next; // Insert at the head
        thread_list->next = t;
        thread_list = t;  // New tail
    }
}

// Remove a thread from the circular list
static void list_remove(Thread *t)
{
    if (!thread_list)
        return;

    Thread *prev = thread_list;
    while (prev->next != t && prev->next != thread_list)
        prev = prev->next;

    if (prev->next != t) // Thread not found
        return;

    prev->next = t->next; // Unlink the thread

    if (t == thread_list) // If removing the tail
        thread_list = (t == prev) ? NULL : prev;
}

// Helper function for starting thread function
static void thread_init_helper(uintptr_t fptr, uintptr_t argptr)
{
    ThreadFunc func = (ThreadFunc)fptr;
    void *arg = (void *)argptr;

    func(arg);     // Run the user-provided function
    thread_exit(NULL);  // Thread terminates after function
}

// SIGALRM handler for timer-based preemption
static void timer_handler(int sig)
{
    (void)sig;   // Unused parameter

    if (preempt)
        thread_yield();  // Preempt if allowed
}

// Initialize threading system
void thread_init(void)
{
    // Register main thread
    Thread *main = calloc(1, sizeof(Thread));
    getcontext(&main->context);
    main->stack = NULL;  // Uses process stack
    main->finished = false;
    list_add(main);
    current_thread = main;

    // Set 10 ms periodic timer (preemption)
    struct sigaction sa = {0};
    sa.sa_handler = timer_handler;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGALRM, &sa, NULL);

    struct itimerval tv;
    tv.it_interval.tv_sec  = 0;
    tv.it_interval.tv_usec = 10000;  // 10 ms
    tv.it_value = tv.it_interval;
    setitimer(ITIMER_REAL, &tv, NULL);
}

// Create a new thread
int thread_create(Thread **new_thr, ThreadFunc func, void *arg)
{
    if (!current_thread)
        thread_init();

    Thread *t = calloc(1, sizeof(Thread));
    if (!t)
        return -1;

    getcontext(&t->context);

    t->stack = malloc(THREAD_STACK_SIZE);
    if (!t->stack)
    {
        free(t);
        return -1;
    }

    t->context.uc_stack.ss_sp = t->stack;
    t->context.uc_stack.ss_size = THREAD_STACK_SIZE;
    t->context.uc_link = NULL;

    makecontext(&t->context, (void (*)(void))thread_init_helper, 2, (uintptr_t)func, (uintptr_t)arg);

    list_add(t);

    if (new_thr)
        *new_thr = t;
    return 0;
}

// Round-robin thread scheduler
void thread_schedule(void)
{
    Thread *prev = current_thread;
    Thread *next = current_thread->next;

    while (next != current_thread && next->finished)
        next = next->next;

    if (next->finished)
        exit(0);  // No runnable threads left

    current_thread = next;
    swapcontext(&prev->context, &next->context);

    if (prev->finished)
    {
        free(prev->stack);
        free(prev);
    }
}

// Yield to next thread
void thread_yield(void) { thread_schedule(); }

// Terminate the current thread
void thread_exit(void *retval)
{
    (void)retval;
    current_thread->finished = true;
    list_remove(current_thread);
    thread_schedule();  // Switch context (never returns)
}
