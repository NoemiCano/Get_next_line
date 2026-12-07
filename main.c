#include <fcntl.h> // Es necesario para el O_RDONLY porque es necesario abrir primero el archivo para poder hacer las pruebas
#include <stdio.h>
#include "get_next_line.h"

char	*get_next_line(int fd);

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("quijote.txt", O_RDONLY);
	while ((line = get_next_line(fd)) != NULL)
	{
		printf("%s", line);
		free(line);
	}
	close(fd);
	return (0);
}