#include <stdio.h>
#include <stdlib.h>
#include "queue.h"
#include "User.h"

int main(int argc, char* argv[]) {
	if (argc != 2) {
		fprintf(stderr, "Usage: %s <number_of_users>\n", argv[0]); 
		return EXIT_FAILURE;
	}

	int count = atoi(argv[1]);
	if (count <= 0) {
		fprintf(stderr, "Error: number of users must be a positive integer\n");
		return EXIT_FAILURE;
	}

	Queue q;
	queue_init(&q);

	printf("Generating %d random users...\n\n", count); 

	if (queue_fill_random(&q, count) != 0) {
		fprintf(stderr, "Error: failed to populate the queue.\n");
		return EXIT_FAILURE;
	}

	printf("%-5s  %-12s  %-5s  %-8s\n", "#", "Username", "Level", "Faction");
	printf("-----  ------------  -----  --------\n");

	int position = 1;
	User current;

	while (!queue_is_empty(&q)) {
		if (queue_dequeue(&q, &current) != 0) {
			fprintf(stderr, "Error: unexpected dequeue failure.\n");
			return EXIT_FAILURE;
		}
		printf("%-5d  %-12s  %-5d  %-8s\n",
			position,
			current.username,
			current.level,
			faction_to_string(current.faction));
		position++;
	}

	printf("\nAll users dequeued. Queue is now empty.\n");
	return EXIT_SUCCESS;
}  