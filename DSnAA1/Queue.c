#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "queue.h"
#include "User.h"

const char* faction_to_string(Faction f) {
	switch (f) {
	case FACTION_RED:   return "Red";
	case FACTION_BLUE:  return "Blue";
	case FACTION_GREEN: return "Green";
	default:            return "Unknown";
	}
}

void queue_init(Queue* q) {
	q->head = NULL;
	q->tail = NULL;
}

int queue_is_empty(const Queue* q) {
	return q->head == NULL;
}

int queue_enqueue(Queue* q, User user) {
	QueueNode* node = malloc(sizeof(QueueNode));
	if (node == NULL) {
		fprintf(stderr, "queue_enqueue: malloc failed\n");
		return 1;
	}

	node->data = user;
	node->next = NULL;

	if (queue_is_empty(q)) {
		q->head = node;
		q->tail = node;
	}
	else {
		q->tail->next = node;
		q->tail = node;
	}
	return 0;
}

int queue_dequeue(Queue* q, User* out) {
	QueueNode* removed;

	if (queue_is_empty(q)) {
		fprintf(stderr, "queue_dequeue: queue is empty\n");
		return 1;
	}

	removed = q->head;
	*out = removed->data;

	q->head = removed->next;
	if (q->head == NULL) {
		q->tail = NULL;
	}

	free(removed);
	return 0;
}

int queue_fill_random(Queue* q, int count) {
	static const char CHARSET[] = "abcdefghijklmnopqrstuvwxyz0123456789";
	int i;
	int c;
	User u;

	srand((unsigned int)time(NULL));

	for (i = 0; i < count; i++) {
		for (c = 0; c < 10; c++) {
			u.username[c] = CHARSET[rand() % 36];
		}
		u.username[10] = '\0';

		u.level = (rand() % 60) + 1;
		u.faction = (Faction)(rand() % 3);

		if (queue_enqueue(q, u) != 0) {
			fprintf(stderr, "queue_fill_random: failed on user %d\n", i);
			return 1;
		}
	}
	return 0;
}