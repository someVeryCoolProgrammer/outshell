#include <stdio.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <stdlib.h>
#endif

#include <launchProgram/launch.h>

bool
launch(int argc, char **argv)
{
	/* Returns:
	 *	A boolean value based on if the program was able to launch.
	 *	true  = Program was able to launch.
	 *	false = Program was not about to launch or is not a program.
	 * */

#ifdef _WIN32
	STARTUPINFO si;
	PROCESS_INFORMATION pi;

	ZeroMemory(&si, sizeof(si));
	si.cb = sizeof(si);
	ZeroMemory(&pi, sizeof(pi));

	if (argc == 0) {
		return false;
	}

	if (CreateProcessA(NULL, argv[0], NULL, NULL, false, 0, NULL, NULL, &si,
			  &pi) != 0) {
		
		WaitForSingleObject(pi.hProcess, INFINITE);
		CloseHandle(pi.hProcess);
		CloseHandle(pi.hThread);
		
		if (WaitForSingleObject(pi.hProcess, 0)) {
			return true;
		}
	} else {
		fprintf(stderr, "\033[31mFailed to launch program. Try restarting outshell.\033[0m\n");	

		CloseHandle(pi.hProcess);
		CloseHandle(pi.hThread);
	
		return false;	
	}
#else
	fprintf(stderr, "outshell cannot launch apps if you are on unix based operating "
	       "systems.\n");
	return false;
#endif
	return 0;
}
