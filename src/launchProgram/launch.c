#include <stdio.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#endif

#include <launchProgram/launch.h>

/* There  are no error messages for launching external programs
 * as they may trigger with invalid user input. */
bool
launch(int argc, char **argv)
{
#ifdef _WIN32
	STARTUPINFO startUpInfo;
	PROCESS_INFORMATION processInfo;

	ZeroMemory(&startUpInfo, sizeof(startUpInfo));
	startUpInfo.cb = sizeof(startUpInfo);
	ZeroMemory(&processInfo, sizeof(processInfo));

	if (argc == 0) {
		return false;
	}

	char userInput[BUFFER];
	userInput[0] = '\0';

	for (int i = 0; i < argc; i++) {
		strcat(strcat(userInput, " "), argv[i]);
	}

	for (size_t i = 0; i < strlen(userInput); i++) {
		if (i == 0) {
			userInput[0] = userInput[i + 1];
		}
		userInput[i] = userInput[i + 1];
	}
	
	if (CreateProcessA(NULL, userInput, NULL, NULL, false, 0, NULL, NULL,
			   &startUpInfo, &processInfo) != 0) {

		WaitForSingleObject(processInfo.hProcess, INFINITE);
		CloseHandle(processInfo.hProcess);
		CloseHandle(processInfo.hThread);

		if (WaitForSingleObject(processInfo.hProcess, 0) != 0) {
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
