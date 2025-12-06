#ifndef LIFE_H
#define LIFE_H
#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>

typedef struct s_data
{
	int he;
	int wi;
	int turn;
	char** map;
}t_data;

#endif