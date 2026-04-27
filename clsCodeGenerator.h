#pragma once

#include <iostream>
#include <string>
#include <fstream>
#include <vector>

using namespace std;

class clsCodeGenerator
{
public:
	enum enMode { AppendMode = 0, OutMode = 1 };
	class clsVariable { 
	public:
		string variable_type;
		string variable_name;
		string variable_name_without_;
		clsVariable(string variable_type, string variable_name) {
			this->variable_type = variable_type;
			this->variable_name = variable_name;
			this->variable_name_without_ = _Remove_(variable_name);
		}
	};

private:
	string _ClassName;
	string _FilePath;
	vector<clsVariable> _DataMembers;

	static vector<string> _Split(string source, string delimiter) {
		vector<string> strings;
		int pos = 0;
		string word;

		while ((pos = source.find(delimiter)) != std::string::npos) {
			word = source.substr(0, pos);
			if (word != "") {
				strings.push_back(word);
			}
			source.erase(0, pos + delimiter.length());
		}
		if (source.length() != 0) strings.push_back(source);

		return strings;
	}

	static string _GenerateVariable(clsVariable _variable, bool remove_ = false) {
		string result = "";
		
		if (remove_) result += _variable.variable_type + " " + _variable.variable_name_without_;
		else result += _variable.variable_type + " " + _variable.variable_name;

		return result;
	}

	static string _Remove_(string record) {
		int pos = 0;
		if (record[0] == '_') record.erase(0, 1);
		return record;
	}

	string _GenerateConstructorParameters() {
		string result = "";
		for (int i = 0; i < _DataMembers.size(); i++) {
			if (i != _DataMembers.size() - 1) result += _GenerateVariable(_DataMembers[i], true) + ", ";
			else result += _GenerateVariable(_DataMembers[i], true);
		}
		return result;
	}

	//static string _GetVariableName(string record, bool remove_ = false) {
	//	vector<string> data = _Split(record, Splitor);
	//	if (remove_) return _Remove_(data[1]);
	//	else return data[1];
	//}
	//static string _GetVariableType(string record) {
	//	vector<string> data = _Split(record, Splitor);
	//	return data[0];
	//}
	static string _GetGetterName(clsVariable _variable) {
		return "Get" + _variable.variable_name_without_;
	}
	static string _GetSetterName(clsVariable _variable) {
		return "Set" + _variable.variable_name_without_;
	}

	string _GenerateConstructorBody() {
		string result = "";
		for (clsVariable& v : DataMembers) {
			result += "\tthis->" + v.variable_name + " = " + v.variable_name_without_ + ";\n";
		}
		return result;
	}

	static string _GenerateGetter(clsVariable _variable) {
		string result = "";

		result += _variable.variable_type + " " + _GetGetterName(_variable) + "() " + "{ return " + _variable.variable_name + "; }";
		return result;
	}
	static string _GenerateSetter(clsVariable _variable) {
		string result = "";

		result += "void " + _GetSetterName(_variable) + "(" + _variable.variable_type + " " + _variable.variable_name_without_ + ") "
			+ "{ this->" + _variable.variable_name + " = " + _variable.variable_name_without_ + "; }";
		return result;
	}
	static string _GenerateProperty(clsVariable _variable) {
		string result = "";

		result += "__declspec(property(get = " + _GetGetterName(_variable) + ", put = " + _GetSetterName(_variable) + ")) " 
			+ _variable.variable_type + " " + _variable.variable_name_without_ + ";";

		return result;
	}

public:
	clsCodeGenerator(string file_path, string class_name, vector<clsVariable> data_members) {
		this->_ClassName = class_name;
		this->_DataMembers = data_members;
		this->_FilePath = file_path;
	}

	string GetClassName() { return _ClassName; }
	void SetClassName(string class_name) { this->_ClassName = class_name; }
	__declspec(property(get = GetClassName, put = SetClassName)) string ClassName;

	string GetFilePath() { return _FilePath; }
	void SetFilePath(string file_path) { this->_FilePath = file_path; }
	__declspec(property(get = GetFilePath, put = SetFilePath)) string FilePath;

	vector<clsVariable> GetDataMembers() { return _DataMembers; }
	void SetDataMembers(vector<clsVariable> data_members) { this->_DataMembers = data_members; }
	__declspec(property(get = GetDataMembers, put = SetDataMembers)) vector<clsVariable> DataMembers;

	void GenerateVariables(enMode mode) {
		fstream my_file;

		if (mode == enMode::AppendMode) my_file.open(FilePath, ios::out | ios::app);
		else my_file.open(FilePath, ios::out);

		if (my_file.is_open()) {
			for (clsVariable& v : DataMembers) {
				my_file << _GenerateVariable(v, false) << ";" << endl;
			}
			my_file.close();
		}
	}

	void GenerateConstructor(enMode mode) {
		fstream my_file;

		if (mode == enMode::AppendMode) my_file.open(FilePath, ios::out | ios::app);
		else my_file.open(FilePath, ios::out);

		if (my_file.is_open()) {
			string parameters = _GenerateConstructorParameters();
			
			my_file << ClassName << "(" << parameters << ")" << " {" << endl;
			my_file << _GenerateConstructorBody();
			my_file << "}";
			my_file << endl;
			my_file.close();
		}
	}

	void GenerateGetters(enMode mode) {
		fstream my_file;

		if (mode == enMode::AppendMode) my_file.open(FilePath, ios::out | ios::app);
		else my_file.open(FilePath, ios::out);

		if (my_file.is_open()) {
			for (clsVariable& v : DataMembers) {
				my_file << _GenerateGetter(v) << endl;
			}
			my_file.close();
		}
	}
	void GenerateSetters(enMode mode) {
		fstream my_file;

		if (mode == enMode::AppendMode) my_file.open(FilePath, ios::out | ios::app);
		else my_file.open(FilePath, ios::out);

		if (my_file.is_open()) {
			for (clsVariable& v : DataMembers) {
				my_file << _GenerateSetter(v) << endl;
			}
			my_file.close();
		}
	}
	void GenerateProperties(enMode mode) {
		fstream my_file;

		if (mode == enMode::AppendMode) my_file.open(FilePath, ios::out | ios::app);
		else my_file.open(FilePath, ios::out);

		if (my_file.is_open()) {
			for (clsVariable& v : DataMembers) {
				my_file << _GenerateProperty(v) << endl;
			}
			my_file.close();
		}
	}

	void GenerateClass() {
		fstream my_file;
		my_file.open(FilePath, ios::out);

		if (my_file.is_open()) {
			// put class name
			my_file << "class " << ClassName << endl << "{ " << endl;

			// put the private keyword
			my_file << "private:" << endl;

			// generate variables
			for (clsVariable& v : DataMembers) {
				my_file << "\t" << _GenerateVariable(v) << ";" << endl;
			}
			my_file << endl;

			// put the public keyword
			my_file << "public: " << endl;
			
			// generate constructor
			my_file.close();
			GenerateConstructor(enMode::AppendMode);

			my_file.open(FilePath, ios::out | ios::app);
			if (my_file.is_open()) {
				for (clsVariable& v : DataMembers) {
					my_file << "\t" << _GenerateGetter(v) << endl;
					my_file << "\t" << _GenerateSetter(v) << endl;
					my_file << "\t" << _GenerateProperty(v) << endl;
					my_file << endl;
				}

				// close the class
				my_file << "};" << endl;
				my_file.close();
			}
		}
	}
};

