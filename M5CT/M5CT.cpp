#include <iostream>
#include <fstream>
#include "MyFunctions.h"

// Global Variables
std::string workingdir = "";

// Function Prototypes
std::string cmd(const std::string commandstr);
std::string get_user_input(std::string prompt, unsigned int max_length);
bool   append_text_to_file(std::string filename, std::string text, std::string end_line);
bool   WriteUserTextToFile();
bool   ExitLoop(std::string prompt);

int main()
{// Main function of the program.
    bool   exit       = false;
    std::string user_input = "";
    std::string err_msg    = "";


    while (!exit)
    {// Main loop of the program.
        system("cls");

        if (err_msg.length() > 0)
        {// Displays message if there is one.
            std::cout << "MESSAGE: " << err_msg << std::endl;
            err_msg = "";
        }

        // Displays the menu to the user.
        std::cout <<
            "Select an option:\n" <<
            "\t1. Append Text to File\n" <<
            "\t2. Exit" << std::endl <<
            "Option > ";
        std::getline(std::cin, user_input);

        if (user_input == "1")
        {// User selected option 1.
            if (!WriteUserTextToFile())
			{// If WriteUserTextToFile returns false, the user cancelled the operation.
                err_msg = "User Cancelled. . .";
            }
        }
        else if (user_input == "2")
        {// User selected option 2, they want to exit the program.
            // Calls ExitLoop function to ask the user if they are sure they want to exit.
            // If the user responds with a yes, exit will be set to true and the loop will end.
            // If the user responds with a no, exit will remain false and the loop will continue.
            exit = ExitLoop("Are you sure you want to exit the program?");
        }
        else
        {// User entered an invalid response, sets error message.
            err_msg = "\"" + user_input + "\" is not a valid response!";
        }

        // Clears user_input for the next iteration.
        user_input = "";
    }
}

bool WriteUserTextToFile()
{// Allows the user to select a file from the a directory (defaults to the current working directory) and append text to it.
	// Variable Declarations.
    unsigned int      filecount  = 0;
    bool              exit       = false;
	std::string       user_input = "";
	std::string       err_msg    = "";
    std::string       appendstr  = "";

    if (workingdir.length() == 0)
	{// If workingdir has not been set yet, set it to the current working directory.
        workingdir = MyFunctions::replace(cmd("CD"), "\n", "");
    }

    while (!exit)
	{// Main loop of the function.
		// Gets a list of files in the current working directory.
        std::string* filelist = MyFunctions::split(cmd("DIR /B /A-D \"" + workingdir + "\""), "\n", filecount);

        system("cls");

        if (err_msg.length() > 0)
		{// Displays Error message (if any) to the user.
			std::cout << "ERROR: " << err_msg << std::endl;
			err_msg = "";
        }

		// Displays the menu to the user.
        std::cout << "Current Working Directory: " << workingdir << std::endl;
        
        if (appendstr.length() > 0)
		{// If appendstr has been set, display it to the user.
            std::cout << "Append std::string: \"" << appendstr << "\"" << std::endl;
        }

		// Prompts the user to select a file or an option from the list.
        std::cout << "Please select a file from the current working directory to append:" << std::endl;

        for (unsigned int i = 0; (i < (filecount - 1)); i++)
		{// Displays the list of files in the current working directory.
            std::cout << (i + 1) << ".) " << filelist[i] << std::endl;
        }

		// Displays the control options to the user.
        std::cout << filecount << ".) Change Append Text" << std::endl;
        std::cout << (filecount + 1) << ".) Change Working Directory" << std::endl;
        std::cout << (filecount + 2) << ".) Exit" << std::endl;

        std::cout << "Option > ";

		// Reads user input into user_input variable.
		std::getline(std::cin, user_input);

        if (MyFunctions::isint_str(user_input))
		{// If the user input is a valid integer string, convert it to an integer and process it.
			unsigned int selection = MyFunctions::strToInt(user_input);

            if (selection == (filecount + 2))
			{// User selected the exit option, calls ExitLoop function to ask the user if they are sure they want to exit.
                exit = ExitLoop("Are you sure you want to cancel?");
            }
            else if (selection == (filecount + 1))
			{// User selected the change working directory option, prompts the user for a new working directory.
                bool         dirsafe  = true;
                unsigned int dircount = 0;
                std::string  dirtest  = get_user_input("Enter new working directory (Max 256 Characters): ", 256);
				std::string* dirlist  = MyFunctions::split(dirtest, "\\", dircount);

                for (unsigned int i = 0; (i < dircount); i++)
				{// Checks the new working directory for any instances of "." or ".." to prevent directory traversal attacks.
                    if ((dirlist[i] == ".") || (dirlist[i] == ".."))
					{// If the user entered a directory that is not allowed, sets dirsafe to false.
                        dirsafe = false;
                    }
                }

                if (dirsafe)
				{// If the user entered a directory that is allowed, sets workingdir to the new directory.
					workingdir = dirtest;
                }
                else
				{// If the user entered a directory that is not allowed, sets error message.
					err_msg = "Directory not allowed!";
                }

				// Deallocates dynamically allocated memory containing directory list.
				delete[] dirlist;
            }
            else if (selection == filecount)
			{// User selected the change append text option, prompts the user for a new append string.
				appendstr = get_user_input("Enter Text to Append (Max 64 Characters): ", 64);
            }
            else if ((selection > 0) && (selection <= (filecount + 1)))
			{// User selected a file from the list, appends the text to the selected file.
                if (appendstr.length() == 0)
				{// If appendstr has not been set yet, prompts the user for it. Does not prompt if the user has already set the append text.
                    appendstr = get_user_input("Enter Text to Append (Max 64 Characters): ", 64);
                }

                if (!append_text_to_file(workingdir + "\\" + (filelist[selection - 1]), appendstr + "\n", "\n"))
				{// If the append operation fails, sets error message, user is prompted to select another file, change the working directory, or cancel.
                 // The value already set in the appendstr variable is then appended to the newly selected file unless the user changes it before selecting a file.
                    err_msg = "Unable to append text to \"" + filelist[selection - 1] + "\"!\n" +
                        "Please select another file from the list, change the working directory or cancel.\n";
				}
                else
				{// Append operation was successful, function will return true.
                    return (true);
                }
            }
            else
			{// User entered an invalid response, sets error message.
				err_msg = "\"" + user_input + "\" is not a valid response!";
            }
        }
        else
		{// User entered an invalid response, sets error message.
			err_msg = "\"" + user_input + "\" is not a valid response!";
        }

		// Deallocates dynamically allocated memory containing file list.
        delete[] filelist;
    }

    return (false);
}

std::string get_user_input(std::string prompt, unsigned int max_length)
{// Prompts the user for input and returns the input as a std::string.
	// Variable Declarations.
    std::string user_input = "";
	std::string err_msg    = "";

    do
	{// Runs at least once. Promps user for input.
        system("cls");

        if (err_msg.length() > 0)
		{// Displays Error message (if any) to the user.
			std::cout << "ERROR: " << err_msg << std::endl;
			err_msg = "";
        }

		// Prompts user for input.
        std::cout << prompt;

		// Reads user input into user_input variable.
        std::getline(std::cin, user_input);
        
        if (user_input.length() > max_length)
		{// If the user input exceeds max_length characters, sets error message.
            err_msg = "Input exceeds maximum length of " + MyFunctions::intToStr(max_length) + " characters!";
        }
    } while (err_msg.length() > 0);

	return (user_input);
}

bool append_text_to_file(std::string filename, std::string text, std::string end_line)
{// Appends the specified text to the specified file, returns true if successful, false otherwise.
	// Variable Declarations.
    std::ofstream fout(filename, std::ios::app);

    if (fout.is_open())
	{// If the file was opened successfully, appends the text to the file.
        fout << text << end_line;

        fout.close();
        return (true);
    }
    else
	{// If the file could not be opened, returns false.
		return (false);
    }
}

std::string cmd(const std::string commandstr)
{// Executes a command in the system's command line and returns the output as a std::string.
    std::string result = "";
    char   buffer[64];
    FILE*  pipe;
    // Opens a pipe to the command line.
    pipe = _popen(commandstr.c_str(), "r");
    if (!pipe)
    {// If the pipe fails to open, return an error message.
        return "ERROR";
    }
    // Reads the output of the command line into the buffer.
    while (fgets(buffer, sizeof(buffer), pipe) != NULL)
    {
        result += buffer;
    }
    // Closes the pipe.
    _pclose(pipe);
    return result;
}

bool ExitLoop(std::string prompt)
{// Prompts the user to ask if they are sure they want to exit the menu they are in.
    bool   exit = false;
    std::string user_input = "";
    std::string msg = "";

    do
    {// Runs at least once.
        system("cls");
        if (msg.length() > 0)
        {// Displays Error message (if any) to the user.
            std::cout << "ERROR: " << msg << std::endl;
            msg = "";
        }

        // Prompts user for input.
        std::cout << prompt << " (y/n): ";
        std::getline(std::cin, user_input);

        if ((MyFunctions::ToUpperCase(user_input) == "Y") || (MyFunctions::ToUpperCase(user_input) == "YES"))
        {// User responded with a yes, they will exit the menu they are in.
            msg = "";
            exit = true;
        }
        else if ((MyFunctions::ToUpperCase(user_input) == "N") || (MyFunctions::ToUpperCase(user_input) == "NO"))
        {// User responded with a no, they will remain in the menu they are in. Current prompt will exit because the msg std::string is blank.
            msg = "";
        }
        else
        {// User entered an invalid response, error message is set and will be displayed at the start of the next iteration.
            msg = "<ERROR>: \"" + user_input + "\" is not a valid entry!";
        }

        // Clears user_input for the next iteration.
        user_input = "";
    } while (msg.length() > 0);

    return (exit);
}