#include <string.h>
#include <utils/buffer_size.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#endif

#include "launch.h"

/* There are no error messages for launching external programs
 * as they may trigger with invalid user input. */
bool
launch(size_t argc, char **argv)
{
#ifdef _WIN32
	STARTUPINFO start_up_info;
	PROCESS_INFORMATION process_info;

	ZeroMemory(&start_up_info, sizeof(start_up_info));
	start_up_info.cb = sizeof(start_up_info);
	ZeroMemory(&process_info, sizeof(process_info));

	char user_input[BUFFER];
	user_input[0] = '\0';

	for (size_t i = 0; i < argc; i++) {
		strcat(strcat(user_input, " "), argv[i]);
	}

	for (size_t i = 0; i < strlen(user_input); i++) {
		user_input[i] = user_input[i + 1];
	}

	if (CreateProcessA(NULL, user_input, NULL, NULL, false, 0, NULL, NULL,
			   &start_up_info, &process_info) != 0) {

		WaitForSingleObject(process_info.hProcess, INFINITE);

		/* Moving these inside the if statement launches the program,
		 * but raises the error with invalid user input. */
		CloseHandle(process_info.hProcess);
		CloseHandle(process_info.hThread);

		if (WaitForSingleObject(process_info.hProcess, 0) != 0) {
			return true;
		}
	}
	return false;
#else
	int status;
	pid_t pid, wpid;

	pid = fork();

	if (pid == 0 && execvp(argv[0], argv) == -1) {
		return false;
	} else if (pid < 0) {
		return false;
	} else {
		do {
			wpid = waitpid(pid, &status, WUNTRACED);
		} while (!WIFSIGNALED(status) && !WIFEXITED(status));
	}
#endif
	return 0;
}
