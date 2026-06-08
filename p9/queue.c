/*
Nome: Fernando de Barros Castro
GRR: 20232371
*/

#include "queue.h"
#include <stdio.h>

FILE* file;

int queue_size (queue_t *queue) {
	if (queue == NULL) {
		return 0;
	}

	int cont = 1;
	queue_t *node = queue->next;
	while (node != queue) {
		cont++;
		node = node->next;
	}

	return cont;
}

void queue_print (char *name, queue_t *queue, void print_elem (void*) ) {
	printf("%s: [", name);
	if (queue == NULL) {
		printf("]\n");
		return;
	}

	queue_t *node = queue;
	while (1) {
		print_elem(node);
		node = node->next;
		if (node == queue) {break;}
		printf(" ");
	}
	printf("]\n");
}

int queue_append (queue_t **queue, queue_t *elem) {
	if (elem == NULL) {
		printf("Invalid pointer to element\n");
		return -1;
	}
	if (elem->prev != NULL || elem->next != NULL) {
		printf("Element is already part of a queue [queue_append]\n");
		fflush(stdout);
		return -2;
	}
	if (queue == NULL) {
		printf("Invalid pointer to queue pointer [queue_append]\n");
		return -3;
	}
	if (*queue == NULL) {
		elem->prev = elem->next = elem;
		*queue = elem;
		return 0;
	}

	elem->prev = (*queue)->prev;
	elem->next = (*queue);
	elem->prev->next = elem;
	elem->next->prev = elem;

	return 0;
}

int queue_remove (queue_t **queue, queue_t *elem) {
	if (elem == NULL) {
		printf("Invalid pointer to element\n");
		return -1;
	}
	if (queue == NULL) {
		printf("Invalid pointer to queue pointer [queue_remove]\n");
		return -2;
	}
	if (*queue == NULL) {
		printf("Empty queue\n");
		return -3;
	}
	if (*queue == elem) {
		if (elem == elem->next) {
			*queue = NULL;
		} else {
			elem->prev->next = elem->next;
			elem->next->prev = elem->prev;
			*queue = elem->next;
		}
		elem->next = elem->prev = NULL;

		return 0;
	}

	queue_t *node = (*queue)->next;
	while (node != *queue) {
		if (node == elem) {
			node->prev->next = node->next;
			node->next->prev = node->prev;
			node->next = node->prev = NULL;
			return 0;
		}
		node = node->next;
	}
	printf("Element not found\n");

	return -1;
}
