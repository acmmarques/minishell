#include <unistd.h>
#include <stdio.h>
#include <sys/wait.h>

int	main()
{
	/*
	int pipe(int pipefd[2]);
	pipefd[0] is read end of the pipe
	pipefd[1] is write end of the pipe
	*/
	int	fd[2];
	pid_t fork_res;

	pipe(fd);

	fork_res = fork();
	if (fork_res == 0)
	{
		//CHILD BLOCK
		dup2(fd[1], 1);
		close(fd[1]);
		char *args[2];
		args[0] = "/usr/bin/ls";
		args[1] = NULL;
		execve(args[0], args, NULL);
	}
	else
	{
		//PARENT BLOCK
		close(fd[1]);
		dup2(fd[0], 0);
		close(fd[0]);
		char *args[2];
		args[0] = "/usr/bin/wc";
		args[1] = NULL;
		execve(args[0], args, NULL);
	}
	return (0);
}
