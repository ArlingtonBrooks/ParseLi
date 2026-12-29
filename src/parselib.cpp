/*
	A configuration file parsing library
	Copyright (C) 2023  Arlington Brooks

	This library is free software; you can redistribute it and/or
	modify it under the terms of the GNU Lesser General Public
	License as published by the Free Software Foundation; either
	version 2.1 of the License, or (at your option) any later version.

	This library is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
	Lesser General Public License for more details.

	You should have received a copy of the GNU Lesser General Public
	License along with this library; if not, write to the Free Software
	Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301
	USA
*/

/*
	This library was initially developed in 2016 for a personal project, 
	however has been updated recently to suit new demands.
	Initial release under GPL was in 2019.
	Initial git commit to GitHub was in 2022.
	License was updated in 2023 to use LGPL license
*/

#ifndef PARSELIB_CPP_
#define PARSELIB_CPP_ 1

#include "parselib.hpp" //Dict

namespace ParseLi {

/**
 * This function is provided to help make string comparisons easier
 * @param S1      Reference to constant string to be compared
 * @param S2      Reference to constant string to be compared
 * @returns true if strings are equal (ignoring case)
 * @returns false otherwise
 * @note This should be reasonably fast, but in the worst case will produce a
 * compute time on the order of the two string lengths.
 */
bool StringsEqualIgnoreCase(std::string const &S1, std::string const &S2)
{
	if (S1.length() == S2.length()) {
		for (unsigned i = 0; i < S1.length(); i++) 
			if (std::tolower(S1[i]) != std::tolower(S2[i])) return false;
	} else {
		return false;
	}

	return true;
}

inline namespace V_0_0_5 {
/**
 * @param key Lookup value corresponding to `val`
 * @param val Value added with key `key`
 * @return `True` if successful, `False` otherwise
*/
bool Dict::add(std::string const &Key, double value, bool enforce = false)
{
	std::lock_guard<std::mutex> lock(DictMutex);
	if (CheckKey(Key)) {
		if (!CheckDouble(Key)) {
			std::cerr << "Key: " << Key << "; value: " << value << " already defined by a different type. \n";
			throw std::runtime_error("Error reading key: a key cannot be defined by multiple types.\n");
		} else {
			if (DoubleMap[Key] != value) {
				if (GetEnforce(Key)) {
					std::cerr << "Value is mismatched: " << value << " vs " << DoubleMap[Key] << "\n";
					if (enforce)
						throw std::runtime_error("Attempted to set enforced value twice\n");
				}
			}
		}
		EnforcementMap[Key] |= enforce;
	} else {
		EnforcementMap.emplace(Key, enforce);
	}
	return DoubleMap.emplace(Key,value).second;
}

//integer overload for Dict::add
bool Dict::add(std::string const &Key, int value, bool enforce = false)
{
	std::lock_guard<std::mutex> lock(DictMutex);
	if (CheckKey(Key)) {
		if (!CheckInt(Key)) {
			std::cerr << "Key: " << Key << "; value: " << value << " already defined by a different type. \n";
			throw std::runtime_error("Error reading key: a key cannot be defined by multiple types.\n");
		} else {
			if (IntMap[Key] != value) {
				if (GetEnforce(Key)) {
					std::cerr << "Value is mismatched: " << value << " vs " << IntMap[Key] << "\n";
					if (enforce)
						throw std::runtime_error("Attempted to set enforced value twice\n");
				}
			}
		}
		EnforcementMap[Key] |= enforce;
	} else {
		EnforcementMap.emplace(Key, enforce);
	}
	return IntMap.emplace(Key,value).second;
}

//std::string overload for Dict::add
bool Dict::add(std::string const &Key, std::string const &value, bool enforce = false)
{
	std::lock_guard<std::mutex> lock(DictMutex);
	if (CheckKey(Key)) {
		if (!CheckString(Key)) {
			std::cerr << "Key: " << Key << "; value: " << value << " already defined by a different type. \n";
			throw std::runtime_error("Error reading key: a key cannot be defined by multiple types.\n");
		} else {
			if (StringMap[Key] != value) {
				if (GetEnforce(Key)) {
					std::cerr << "Value is mismatched: " << value << " vs " << StringMap[Key] << "\n";
					if (enforce)
						throw std::runtime_error("Attempted to set enforced value twice\n");
				}
			}
		}
		EnforcementMap[Key] |= enforce;
	} else {
		EnforcementMap.emplace(Key, enforce);
	}
	return StringMap.emplace(Key,value).second;
}

/**
 * @param key Lookup value corresponding to `val`
 * @param val Value set with key `key`
*/
void Dict::set(std::string const &Key, double value, bool enforce = false)
{
	std::lock_guard<std::mutex> lock(DictMutex);
	if (CheckKey(Key)) {
		if (!CheckDouble(Key)) {
			std::cerr << "Key: " << Key << "; value: " << value << " already defined by a different type. \n";
			throw std::runtime_error("Error reading key: a key cannot be defined by multiple types.\n");
		} else {
			if (DoubleMap[Key] != value) {
				if (GetEnforce(Key)) {
					std::cerr << "Value is mismatched: " << value << " vs " << DoubleMap[Key] << "\n";
					if (enforce)
						throw std::runtime_error("Attempted to set enforced value twice\n");
					else
						return;
				}
			}
		}
		EnforcementMap[Key] |= enforce;
	} else {
		EnforcementMap.emplace(Key, enforce);
	}
	DoubleMap[Key] = value;
}

//integer overload for Dict::set
void Dict::set(std::string const &Key, int value, bool enforce = false)
{
	std::lock_guard<std::mutex> lock(DictMutex);
	if (CheckKey(Key)) {
		if (!CheckInt(Key)) {
			std::cerr << "Key: " << Key << "; value: " << value << " already defined by a different type. \n";
			throw std::runtime_error("Error reading key: a key cannot be defined by multiple types.\n");
		} else {
			if (IntMap[Key] != value) {
				if (GetEnforce(Key)) {
					std::cerr << "Value is mismatched: " << value << " vs " << IntMap[Key] << "\n";
					if (enforce)
						throw std::runtime_error("Attempted to set enforced value twice\n");
					else
						return;
				}
			}
		}
		EnforcementMap[Key] |= enforce;
	} else {
		EnforcementMap.emplace(Key, enforce);
	}
	IntMap[Key] = value;
}

//std::string overload for Dict::set
void Dict::set(std::string const &Key, std::string const &value, bool enforce = false)
{
	std::lock_guard<std::mutex> lock(DictMutex);
	if (CheckKey(Key)) {
		if (!CheckString(Key)) {
			std::cerr << "Key: " << Key << "; value: " << value << " already defined by a different type. \n";
			throw std::runtime_error("Error reading key: a key cannot be defined by multiple types.\n");
		} else {
			if (StringMap[Key] != value) {
				if (enforce && GetEnforce(Key)) {
					std::cerr << "Value is mismatched: " << value << " vs " << StringMap[Key] << "\n";
					if (enforce)
						throw std::runtime_error("Attempted to set enforced value twice\n");
					else
						return;
				}
			}
		}
		EnforcementMap[Key] |= enforce;
	} else {
		EnforcementMap.emplace(Key, enforce);
	}
	StringMap[Key] = value;
}

/**
 * @param key Lookup value corresponding to `val`
 * @param val Value set with key `key`
*/
void Dict::try_set(std::string const &Key, double value, bool enforce = false)
{
	std::lock_guard<std::mutex> lock(DictMutex);
	if (CheckKey(Key)) {
		if (!CheckDouble(Key)) {
			std::cerr << "Key: " << Key << "; value: " << value << " already defined by a different type. \n";
			throw std::runtime_error("Error reading key: a key cannot be defined by multiple types.\n");
		} else {
			if (GetEnforce(Key)) {
				return;
			}
		}
	} else {
		EnforcementMap.emplace(Key, enforce);
	}
	if (!CheckDouble(Key))
		DoubleMap[Key] = value;
}

//integer overload for Dict::try_set
void Dict::try_set(std::string const &Key, int value, bool enforce = false)
{
	std::lock_guard<std::mutex> lock(DictMutex);
	if (CheckKey(Key)) {
		if (!CheckInt(Key)) {
			std::cerr << "Key: " << Key << "; value: " << value << " already defined by a different type. \n";
			throw std::runtime_error("Error reading key: a key cannot be defined by multiple types.\n");
		} else {
			if (GetEnforce(Key)) {
				return;
			}
		}
	} else {
		EnforcementMap.emplace(Key, enforce);
	}
	if (!CheckInt(Key))
		IntMap[Key] = value;
}

//std::string overload for Dict::try_set
void Dict::try_set(std::string const &Key, std::string const &value, bool enforce = false)
{
	std::lock_guard<std::mutex> lock(DictMutex);
	if (CheckKey(Key)) {
		if (!CheckString(Key)) {
			std::cerr << "Key: " << Key << "; value: " << value << " already defined by a different type. \n";
			throw std::runtime_error("Error reading key: a key cannot be defined by multiple types.\n");
		} else {
			if (GetEnforce(Key)) {
				return;
			}
		}
	} else {
		EnforcementMap.emplace(Key, enforce);
	}
	if (!CheckString(Key))
		StringMap[Key] = value;
}

/**
 * @param key Value to look up
 * @return Value corresponding to `key`
 * @throw std::out_of_range if value cannot be found
*/
double Dict::GetDouble(std::string const &key) const
{
	double ret;
	try {
		std::lock_guard<std::mutex> lock(DictMutex);
		ret = DoubleMap.at(key);
	} catch (const std::out_of_range& e){
		std::cerr << "Value \"" << key << "\" out of range of doubles map (maybe this isn't a double?)" << std::endl;
		throw;
	}
	return ret;
}

/**
 * @param key Value to look up
 * @return Value corresponding to `key`
 * @throw std::out_of_range if value cannot be found
*/
int Dict::GetInt(std::string const &key) const
{
	int ret;
	try {
		std::lock_guard<std::mutex> lock(DictMutex);
		ret = IntMap.at(key);
	} catch (const std::out_of_range& e) {
		std::cerr << "Value \"" << key << "\" out of range of int map (maybe this isn't a int?)" << std::endl;
		throw;
	}
	return ret;
}

/**
 * @param key Value to look up
 * @return Value corresponding to `key`
 * @throw std::out_of_range if value cannot be found
*/
std::string Dict::GetString(std::string const &key) const
{
	std::string ret;
	try {
		std::lock_guard<std::mutex> lock(DictMutex);
		ret = StringMap.at(key);
	} catch (const std::out_of_range& e){
		std::cerr << "Value \"" << key << "\" out of range of string map (maybe this isn't a string?)" << std::endl;
		throw;
	}
	return ret;
}

/** @brief Checks if a string contains the word 'true' or 'false'
 * @param value    Value to test
 * @returns true if value is 'true'
 * @returns false if value is 'false'
 * @throws std::runtime_error if value is not 'true' or 'false'
 */
static bool CheckIfStringTrueOrFalse(const std::string &value)
{
	if (value.length() == 4) {
		if (std::tolower(value[0]) == 't' &&
		    std::tolower(value[1]) == 'r' &&
		    std::tolower(value[2]) == 'u' &&
		    std::tolower(value[3]) == 'e') return true;
	} else if (value.length() == 5) {
		if (std::tolower(value[0]) == 'f' &&
		    std::tolower(value[1]) == 'a' &&
		    std::tolower(value[2]) == 'l' &&
		    std::tolower(value[3]) == 's' &&
		    std::tolower(value[4]) == 'e') return false;
	}
	throw std::runtime_error("Unable to convert string to bool");
}

/**
 * @param key Value to look up
 * @return true if string at `key` is "true"
 * @return false if string at `key` is "false"
 * @throw std::out_of_range if value cannot be found
 * @throw std::runtime_error if value is neither true or false
 */
bool Dict::GetBool(std::string const &key) const
{
	bool ret;
	try {
		std::lock_guard<std::mutex> lock(DictMutex);
		ret = CheckIfStringTrueOrFalse(StringMap.at(key));
	} catch (const std::out_of_range& e) {
		std::cerr << "Value \"" << key << "\" out of range of string map (maybe this isn't a string?)" << std::endl;
		throw;
	}
	return ret;
}

/**
 * @param key Value to look up
 * @return `True` if `key` exists, `False` otherwise
*/
bool Dict::CheckDouble(std::string const &key) const
{
	if (DoubleMap.find(key) == DoubleMap.end())
		return false;
	return true;
}

/**
 * @param key Value to look up
 * @return `True` if `key` exists, `False` otherwise
*/
bool Dict::CheckInt(std::string const &key) const
{
	if (IntMap.find(key) == IntMap.end())
		return false;
	return true;
}

/**
 * @param key Value to look up
 * @return `True` if `key` exists, `False` otherwise
*/
bool Dict::CheckString(std::string const &key) const
{
	if (StringMap.find(key) == StringMap.end())
		return false;
	return true;
}

/**
 * @param key Value to look up
 * @return `True` if `key` exists, `False` otherwise
*/
bool Dict::CheckKey(std::string const &key) const
{
	if (EnforcementMap.find(key) == EnforcementMap.end())
		return false;
	return true;
}
/**
 * @param Key Value to look up
 * @return `True` if `Key` is enforced, `False` otherwise
 */
bool Dict::GetEnforce(std::string const &Key) const
{
	if (!CheckKey(Key)) return false;
	if (EnforcementMap.at(Key) == 1) return true;
	return false;
}

//Printout all values from the dictionary
void Dict::Dump() const
{
	using std::cout, std::endl, std::setw;
	std::lock_guard<std::mutex> lock(DictMutex);
	cout << "Dictionary Dump" << endl << endl << "+->Integer Database" << endl;
	//Dump Integers
	cout << "+--->Size: " << IntMap.size() << endl;
	cout << "+---># of Buckets: " << IntMap.bucket_count() << endl;
	cout << "+--->Load Factor: " << IntMap.load_factor() << endl;
	for (auto i : IntMap)// = IntMap.begin(); i != IntMap.end(); ++i)
		cout << setw(20) << std::left << i.first << ": " << i.second << endl;

	//Dump Floats
	cout << "+->Float Database" << endl;
	cout << "+--->Size: " << DoubleMap.size() << endl;
	cout << "+---># of Buckets: " << DoubleMap.bucket_count() << endl;
	cout << "+--->Load Factor: " << DoubleMap.load_factor() << endl;
	for (auto i : DoubleMap)// = DoubleMap.begin(); i != DoubleMap.end(); ++i)
		cout << setw(20) << std::left << i.first << ": " << i.second << endl;

	//Dump Strings
	cout << "+->String Database" << endl;
	cout << "+--->Size: " << StringMap.size() << endl;
	cout << "+---># of Buckets: " << StringMap.bucket_count() << endl;
	cout << "+--->Load Factor: " << StringMap.load_factor() << endl;
	for (auto i : StringMap)// = StringMap.begin(); i != StringMap.end(); ++i)
		cout << setw(20) << std::left << i.first << ": " << i.second << endl;

	//Dump Enforcements
	cout << "+->Enforcement Database" << endl;
	cout << "+--->Size: " << EnforcementMap.size() << endl;
	cout << "+---># of Buckets: " << EnforcementMap.bucket_count() << endl;
	cout << "+--->Load Factor: " << EnforcementMap.load_factor() << endl;
	for (auto i : EnforcementMap)// = EnforcementMap.begin(); i != EnforcementMap.end(); ++i)
		if (i.second == 1) cout << i.first << ": Enforced" << endl;
		else cout << i.first << ": Not enforced" << endl;
}

/**
 * @brief Skips whitespace in a std::string and increments a position indicator accordingly
 * @param LineData      Line data being parsed
 * @param siter         Current string iterator position (incremented to skip whitespace)
 * @returns `true` if whitespace is skipped and input is ready to be parsed
 * @returns `false` if a comment indicator or null character is encountered
 */
static bool SkipStringWhitespace(std::string const &LineData, int &siter)
{
	while ((LineData[siter] == ' ' || LineData[siter] == '\t') && LineData[siter] != '\0' && LineData[siter] != '#')
		siter++;
	if (LineData[siter] == '\0' || LineData[siter] == '#')
		return false;
	return true;
}

/**
 * @brief Reads a word from a std::string and increments a position indicator accordingly (terminates on whitespace)
 * @param LineData      Line data being parsed
 * @param siter         Current string iterator position (incremented to end of word)
 * @returns std::string containing the value read (excluding whitespace characters)
 */
static std::string ReadValue(std::string const &LineData, int& siter)
{
	std::string Value;
	while (LineData[siter] != '\n' && LineData[siter] != '\t' && LineData[siter] != '#' && LineData[siter] != '\0' && LineData[siter] != ' ') {
		Value += LineData[siter];
		siter++;
	}
	return Value;
}

/**
 * @brief Parses a std::string to determine what type of information is contained (string, int, or float)
 * @param ValCheck      Vector of 3 bools indicating if (0) contains numbers, (1) contains a decimal point, (2) contains other characters that are non-numeric
 * @param VarVal        String being tested
 */
static void GetValueType(bool* ValCheck, std::string const &VarVal)
{
	bool ExpForm = false; //Whether string is already categorized as being in exponential form
	ValCheck[0] = false; //Contains numbers
	ValCheck[1] = false; //Contains decimal point
	ValCheck[2] = false; //Contains string data
	for (unsigned int i{0}; i < VarVal.length(); i++) {
		if (VarVal[i] != ' ') {
			if (!ValCheck[0] && ((VarVal[i] >= '0' && VarVal[i] <= '9') || VarVal[i] == '-'))
				ValCheck[0] = true; //Contains integers;
			else if (!ValCheck[1] && VarVal[i] == '.')
				ValCheck[1] = true; //Contains decimal
			else if ((!ValCheck[2] && !((VarVal[i] >= '0' && VarVal[i] <= '9') || VarVal[i] == '-' || VarVal[i] == '+' || VarVal[i] == '.')) || ((VarVal[i] == '.' && ValCheck[1]))) {
				if (VarVal[i] == 'e' || VarVal[i] == 'E') { //Contains exponent
					if (ExpForm) {
						ValCheck[2] = true;
						break; //Nothing can override a string;  Break if this happens.
					} else {
						ValCheck[1] = true;
						ExpForm = true;
					}
				} else {
					ValCheck[2] = true;
					break; //Nothing can override a string;  Break if this happens.
				}
			}
		}
	}
}

/**
 * @brief Stores a value given by VarVal in the dictionary with key VarName
 * @param D             Dictionary object being manipulated
 * @param VarName       Variable name being added to dictionary
 * @param VarVal        Value being added (as std::string; this will be parsed internally)
 * @param ln            Line number (for error handling)
 * @param Buffer        Character array containing line data (for error handling)
 * @param Debug         Error handling flag
 * @returns `true` on successful addition of a value to the dictionary.
 * @returns `false` if a value was not able to be added to the dictionary.
 */
static bool StoreValue(Dict* D, std::string VarName, std::string const &VarVal, int ln, const char* Buffer, bool enforce = false, bool Debug = false)
{
	using std::cerr, std::endl;
	bool ValCheck[3] {0,0,0}; //int, double, string;
	GetValueType(ValCheck,VarVal);
	if (ValCheck[2]) { //String add
		D->set(VarName,VarVal, enforce);
		if (Debug) cerr << "String added: " << VarName << ": " << VarVal << endl;
	} else if (ValCheck[1]) { //(double) float add
		try {D->set(VarName,std::stod(VarVal.c_str()), enforce);}
		catch (const std::invalid_argument &e) {
			cerr << "Failed to parse double " << VarVal << " on line " << ln << ":" << endl;
			cerr << Buffer << endl;
			return false;
		} catch (const std::out_of_range &e) {
			cerr << "Double " << VarVal << " on line " << ln << " is out of range." << endl;
			return false;
		}
		if (Debug) cerr << "Float added: " << VarName << ": " << VarVal << endl;
	} else if (ValCheck[0]) { //int add
		try {D->set(VarName,std::stoi(VarVal.c_str()), enforce);}
		catch (const std::invalid_argument &e) {
			cerr << "Failed to parse int " << VarVal << " on line " << ln << ":" << endl;
			cerr << Buffer << endl;
			return false;
		} catch (const std::out_of_range &e) {
			cerr << "Int " << VarVal << " on line " << ln << " is out of range." << endl;
			return false;
		}
		if (Debug) cerr << "Int added: " << VarName << ": " << VarVal << endl;
	}
	return true;
}

/**
 * @brief Enforces the value of a string (with some limitations)
 * @param filename      Name of file being loaded
 * @param D             Dictionary where information is loaded to
 * @param siter         Current string iterator position (incremented to end of word)
 * @param VarVal        Name of enforced variable being tested
 * @param LineData      Current line being parsed
 * @returns `true` if enforced value is satisfied (or has been added to dictionary)
 * @returns `false` if enforcement is violated by a prior definition
 */
static bool ValueEnforcer(const char* filename, Dict* D, int &siter, std::string &VarVal, std::string &LineData, bool Debug = false) {
	siter++;
	std::string Enforcer = VarVal;
	std::string EnforceVal;
	if (D->CheckKey(Enforcer)) {
		if (D->GetEnforce(Enforcer)) {
			std::cerr << "Warning: enforced value set twice\n";
		}
	}
	while (LineData[siter] != '\n' && LineData[siter] != '\t' && LineData[siter] != '#' && LineData[siter] != '\0' && LineData[siter] != ' ') {
		EnforceVal += LineData[siter];
		siter++;
	}
	return StoreValue(D, Enforcer, EnforceVal, -1, LineData.c_str(), true, Debug);
}

/**
 * @brief Handles a set of input data
 * @param filename      Name of file being loaded
 * @param Buffer        Raw line data buffer
 * @param ln            Line number
 * @param D             Dictionary where information is loaded to
 * @param siter         Current string iterator position (incremented to end of word)
 * @param VarName       Name of variable being handled
 * @param VarVal        Value of variable being handled
 * @param LineData      Current line being parsed
 * @param Debug         Whether to print debug info
 * @returns `true` if line data was handled successfully
 * @returns `false` if something went wrong (outputs to std::cerr)
 */
static bool ValueHandler(const char* filename, const char* Buffer, int &ln, Dict* D, int &siter, std::string &VarName, std::string &VarVal, std::string &LineData, bool Debug = false) 
{
	using std::cerr, std::endl;
	//Include handler (THIS DOES NOT DETECT RECURSION)
	//Recursion detection could be implemented by keeping a running tab of open files
	if (VarName.compare("include") == 0 || VarName.compare("INCLUDE") == 0) {
		if (VarVal.compare(filename) == 0) {
			cerr << "Error in file include: Filename " << VarVal << " cannot include itself (line " << ln << ")" << endl;
			return true;
		}
		ReadConfig(VarVal.c_str(),D,Debug);
		return true;
	} 
	//Warning handler
	if (VarName.compare("WARNING") == 0 || VarName.compare("warning") == 0) {
		cerr << "\x1b[1mWARNING\x1b[0m:";
		cerr << LineData.substr(LineData.find(' ')) << endl;
		return true;
	}
	
	//Enforcement handler (only handles strings)
	if (VarName.compare("enforce") == 0 || VarName.compare("ENFORCE") == 0) {
		bool EnforceSuccess = ValueEnforcer(filename, D, siter, VarVal, LineData);
		if (EnforceSuccess)
			return true;
		else
			return false;
	}
	//Store in dictionary
	if (!StoreValue(D,VarName,VarVal,ln,Buffer,Debug))
		return false;
	
	return true;
}

/**
 * @param filename      Name of the configuration file to read
 * @param D             Dictionary where information is loaded to
 * @param Debug         Whether to print debugging information
 * @return `True` on successful read of config file
 * @return `False` if an error occurs, with accompanying output to stdout
 *
 * @note The following code block represents an example input file
 * 	which will produce a collection of `int`s, `double`s, and
 *	`std::string`s.
 * @note Enforcement handling only checks that the variable has not been 
 * 	differently defined prior to the `ENFORCE` call.  If the variable
 *	is defined afterwards, it is overwritten.  
 *	This could be mitigated by adding a separate dictionary for all
 *	enforced values.
 * @note Enforcement only applies to 'std::string' types.
 * @warning The `include` keyword does not have recursion detection.
 * @note Example inputs:
 * @code{.unparsed}
		#Any line starting with a '#' is considered a comment line.
		#First: define solver type:
		SOLVER REIMANN

		#Second: define initial conditions
		LPRESS 1025.232
		L_a 200. #'.' indicates this is float;

		RPRESS 201.5
		R_a 250. #'.' indicates this is float;
		
		#Define tolerance and max # iterations:
		TOL 0.000001;
		MAXITER 100000; #This is stored as an integer
 * @endcode
*/
bool ReadConfig(const char* filename, Dict* D, bool Debug /*=false*/)
{
	using std::cerr, std::endl;
	//Check file exists (old C-way)
	FILE *f{fopen(filename,"r")};
	if (f == NULL) return false;
	else fclose(f);

	//Open file for reading
	std::ifstream f_in(filename,std::ifstream::in);
	if (Debug) cerr << "Opened " << filename << " for input" << endl;
	
	bool ret = ReadConfig(f_in,D,Debug);
	D->Filename = std::string(filename);
	
	f_in.close();
	return ret;
};

/**
 * @param f_in          Generic stream file input
 * @param D             Dictionary where information is loaded to
 * @param Debug         Whether to print debugging information
 * @return `True` on successful read of config
 * @return `False` if an error occurs, with accompanying output to stdout
*/
bool ReadConfig(std::istream &f_in, Dict* D, bool Debug /*=false*/)
{
	using std::cerr, std::endl;
	f_in.seekg(0,f_in.beg);
	const char* filename = "(streamed input)";
	char Buffer[512];

	int ln{0};
	if (Debug) cerr << "Opened " << filename << " for input" << endl;

	while (f_in) {
		std::string VarName;
		std::string VarVal;
		int siter {0}; //string iter
		ln += 1;
		//Read line from buffer;
		f_in.getline(Buffer,512);

		//Return if file failed to read;
		if (f_in.fail() && !f_in.eof()) {
			cerr << "An error occurred while reading " << filename << ".  Failed to load." << endl;
			cerr << "Characters in buffer: " << endl << Buffer << endl;
			return false;
		}
		if (f_in.eof())
			break;

		if (Debug) cerr << "(" << ln << "): " << Buffer << endl;

		std::string LineData = std::string(Buffer);
		if (!SkipStringWhitespace(LineData,siter))
			continue;

		//Read variable name
		VarName = ReadValue(LineData,siter);
		if (VarName.compare("BREAK") == 0) { //Stop reading on break signal
			if (Debug) cerr << "Encountered \"BREAK\" signal.  Terminating input." << endl;
			break;
		}
		if (VarName.length() < 1)
			continue;
		
		//Read variable value
		if (!SkipStringWhitespace(LineData,siter)) {
			cerr << "Reached end of line " << ln << " while parsing variable: " << LineData << endl;
			return false;
		}
		VarVal = ReadValue(LineData,siter);
		
		if (!ValueHandler(filename, Buffer, ln, D, siter, VarName, VarVal, LineData, Debug))
			return false;
	}
	if (Debug) cerr << "Completed parsing (streamed input)" << endl;
	return true;
};

} //Version
} //namespace ParseLi

#endif
