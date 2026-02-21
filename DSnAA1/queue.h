#pragma once

#include "User.h"

typedef struct QueueNode {
	User data;
	struct QueueNode* next;
}QueueNode;

typedef struct {
	QueueNode* head;
	QueueNode* tail;
}Queue;

void queue_init(Queue* p);

int queue_is_empty(const Queue* q);

int queue_enqueue(Queue* q, User user);

int queue_dequeue(Queue* q, User* out);

int queue_fill_random(Queue* q, int cout);