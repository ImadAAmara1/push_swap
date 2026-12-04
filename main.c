#include "push_swap.h"
#include <stdio.h>

void	initialized_data(t_data *data)
{
	data->strategy = 0;
	data->bench = 0;
	data->index = 0;
	data->inputs = NULL;
	data->size = 0;
}

int	main(int ac, char *av[])
{
	t_data data;
	int parsing_result;
	int returnfill;
	int i;

	initialized_data(&data);
	parsing_result = parsing_to_struct(ac, av, &data);
	if (parsing_result != 0)
	{
		write(2,"Error\n",6);
		return (0);
	}
	printf("Strategy = %d\n", data.strategy);
	printf("Bench = %d\n", data.bench);
	printf("Index = %d\n", data.index);
	printf("Returned value = %d\n", parsing_result);

	returnfill = fill_inputs(ac, av, &data);

	printf("Inputs = %p\n", data.inputs);
	printf("Size = %d\n", data.size);
	printf("Returned values of fillInputs = %d\n", returnfill);

	i = 0;
	while (i < data.size)
	{
		printf("%d\n", data.inputs[i]);
		i++;
	}
	return (0);
}