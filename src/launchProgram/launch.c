#include <stdio.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <stdlib.h>
#endif

#include <launchProgram/launch.h>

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

	const int BUFFER = 4096;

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
	} else {
		return false;
	}
#else
	fprintf(
	    stderr,
	    "outshell cannot launch apps if you are on unix based operating "
	    "systems.\n");

	return false;
#endif
	return 0;
}
