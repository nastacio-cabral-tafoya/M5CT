#pragma once
/*
 * MyFunctions.h
 *
 *  Created on: Aug 16, 2025
 *      Author: Nastacio M Cabral - Tafoya
 */

#ifndef MYFUNCTIONS_H_
#define MYFUNCTIONS_H_
#include <string>
#include <sstream>

namespace MyFunctions
{// Contains functions that I defined myself, I didn't take the time to look for existing libraries. I wanted to familiarize myself with c++ syntax and ways of doing things as much as possible.
	// Function prototypes.
	std::string replace(std::string str, std::string substr, std::string replacement);
	std::string* split(std::string str, std::string delimiter, unsigned int & delimit_count);
	std::string ToUpperCase(std::string str);
	std::string ToLowerCase(std::string str);
	std::string MakeLength(unsigned int target_length, std::string str, char fillchar);
	std::string intToStr(int number);
	int    LocateChar(char ch, char list[], unsigned int size);
	int    power(int base, int exp);
	int    strToInt(std::string str);
	bool   isint(char ch);
	bool   isint_str(std::string str);
	bool   contains(std::string str, std::string substr);

	// List of uppercase and lowercase variables.
	char uppercase[] = { 'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z' };
	char lowercase[] = { 'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k', 'l', 'm', 'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v', 'w', 'x', 'y', 'z' };
	char ints[]      = { '1', '2', '3', '4', '5', '6', '7', '8', '9', '0' };
}

std::string MyFunctions::replace(std::string str, std::string substr, std::string replacement)
{// Replaces all instances of the specified substd::string in the specified std::string with the specified replacement std::string.
	std::string       retval  = "";
	
	if ((str.length() < substr.length()) || (substr.length() == 0))
	{// If the std::string is shorter than the substr, the substr will not be found in the std::string, return the original std::string.
		return (str);
	}

	for (unsigned int i = 0; (i < str.length()); i++)
	{// Loops through the str.
		// Local variables.
		std::string  strtest = "";
		unsigned int j       = 0;

		for (j = i; (((j - i) < substr.length()) && (j < str.length())); j++)
		{// Builds a test std::string to compare to the substr.
			strtest += str[j];
		}

		if (strtest == substr)
		{// If the test std::string matches the substr, append the replacement std::string to the return value and skip ahead in the loop.
			retval += replacement;
			i = (j - 1);
		}
		else
		{// If the test std::string does not match the substr, append the current character to the return value.
			retval += str[i];
		}
	}

	return (retval);
}

bool MyFunctions::contains(std::string str, std::string substr)
{// Returns true if the specified substd::string is found in the specified std::string, false otherwise. If ignorecase is true, the search is case insensitive.
	std::string       strtest = "";

	if (str.length() < substr.length())
	{// If the std::string is shorter than the substr, the substr will not be found in the std::string, return false.
		return (false);
	}

	for (unsigned int i = 0; (i < (str.length() - substr.length())); i++)
	{// Counts the number of delimiters in the std::string.
		strtest = "";

		for (unsigned int j = i; ((j - i) < substr.length()); j++)
		{// Builds a test std::string to compare to the delimiter.
			strtest += str[j];
		}

		if (strtest == substr)
		{// If the test std::string matches the delimiter, substr found, return true.
			return (true);
		}
	}

	// If the loop completes, substr was not found, return false.
	return (false);
}

std::string MyFunctions::intToStr(int number)
{// Converts an integer to a std::string. Used for converting person id integers into std::strings for display.
	std::ostringstream oss;

	// Inserts the integer into the output std::string stream.
	oss << number;

	return (oss.str());
}

std::string* MyFunctions::split(std::string str, std::string delimiter, unsigned int & delimit_count)
{// Splits a std::string into an array of std::strings based on the specified delimiter.
 //The number of resulting substd::strings is returned in the delimit_count reference parameter.
	// Variable Declarations.
	std::string*      retval;
	std::string       strtest = "";
	unsigned int i       = 0;
	unsigned int j       = 0;
	unsigned int index   = 0;

	// Initializes the delimiter count. The std::string is not split, the entire std::string is returned as the only element in the array.
	delimit_count = 1;

	if (str.length() < delimiter.length())
	{// If the std::string is shorter than the deliimiter, the delimiter will not be found in the std::string.
	 // The std::string is not split, and the entire std::string is returned as the only element in the array.
		retval    = new std::string[delimit_count];
		retval[0] = str;
		return (retval);
	}

	for (i = 0; (i < str.length()); i++)
	{// Counts the number of delimiters in the std::string.
		strtest = "";

		for (j = i; (((j - i) < delimiter.length()) && (j < str.length())); j++)
		{// Builds a test std::string to compare to the delimiter.
			strtest += str[j];
		}

		if (strtest == delimiter)
		{// If the test std::string matches the delimiter, increment the delimiter count.
			delimit_count++;
			i = (j - 1);
		}
	}

	// Allocates a new array of length equal to the number of split substd::strings.
	retval = new std::string[delimit_count];

	for (i = 0; (i < str.length()); i++)
	{// Splits the std::string into substd::strings based on the delimiter.
		strtest = "";

		for (j = i; (((j - i) < delimiter.length()) && (j < str.length())); j++)
		{//	Builds a test std::string to compare to the delimiter.
			strtest += str[j];
		}

		if (strtest == delimiter)
		{// If the test std::string matches the delimiter, increment the index to move to the next element in the array.
			index++;
			i = (j - 1);
		}
		else
		{// If the test std::string does not match the delimiter, append the current character to the current element in the array.
			retval[index] += str[i];
		}
	}

	return (retval);
}

int MyFunctions::LocateChar(char ch, char list[], unsigned int length)
{// Locates the index of a char in an array. Returns -1 if not found.
	int retVal = -1;

	for (unsigned int i = 0; (i < length); i++)
	{
		if (list[i] == ch)
		{
			return (i);
		}
	}

	return (retVal);
}

std::string MyFunctions::ToLowerCase(std::string str)
{// Converts upper case characters in a std::string to lower case.
	std::string retVal = str;

	for (unsigned int i = 0; (i < retVal.length()); i++)
	{
		int charLocation = MyFunctions::LocateChar(retVal[i], MyFunctions::uppercase, (sizeof(MyFunctions::uppercase) / sizeof(MyFunctions::uppercase[0])));

		if (charLocation >= 0)
		{
			retVal[i] = MyFunctions::lowercase[charLocation];
		}
	}

	return (retVal);
}

std::string MyFunctions::ToUpperCase(std::string str)
{// Converts lower case characters in a std::string to upper case.
	std::string retVal = str;

	for (unsigned int i = 0; (i < retVal.length()); i++)
	{
		int charLocation = MyFunctions::LocateChar(retVal[i], MyFunctions::lowercase, (sizeof(MyFunctions::lowercase) / sizeof(MyFunctions::lowercase[0])));

		if (charLocation >= 0)
		{
			retVal[i] = MyFunctions::uppercase[charLocation];
		}
	}

	return (retVal);
}

std::string MyFunctions::MakeLength(unsigned int target_length, std::string str, char fillchr)
{// Makes a std::string a certain length if the std::string is less than the specified target length by appending the specified fill char to the end of the std::string.
	std::string retval = str;

	while (retval.length() < target_length)
	{
		retval += fillchr;
	}

	return retval;
}

int MyFunctions::power(int base, int exp)
{// Simple power function dealing with integer values only.
	int retval = 1;

	for (int i = 0; (i < exp); i++)
	{
		retval *= base;
	}

	return (retval);
}

int MyFunctions::strToInt(std::string str)
{// Converts a std::string to an integer. Used for converting user input into an integer such as a person id.
	int retval = 0;
	int place = (str.length() - 1);

	for (unsigned int i = 0; (i < str.length()); i++)
	{
		retval += ((str[i] - 48) * MyFunctions::power(10, place));
		place--;
	}

	return (retval);
}

bool MyFunctions::isint(char ch)
{// Returns true if the specified character is an integer (0-9), returns false otherwise.
	for (unsigned int i = 0; (i < (sizeof(MyFunctions::ints) / sizeof(MyFunctions::ints[0]))); i++)
	{
		if (MyFunctions::ints[i] == ch)
		{
			return (true);
		}
	}

	return (false);
}

bool MyFunctions::isint_str(std::string str)
{// Returns true if the whole std::string is an integer ("1036"), returns false if any part of the std::string is not a valid integer.
	for (unsigned int i = 0; (i < str.length()); i++)
	{
		if (!MyFunctions::isint(str[i]))
		{
			return (false);
		}
	}

	return (true);
}

#endif /* MYFUNCTIONS_H_ */

















































