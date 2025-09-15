#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

struct FileNotFound {
	string message;
	string filename;
};

vector<string> load_words(string filename);

int main()
{
	cout << "The word counter program\n\n";

	string filename = "";
	cout << "Enter a file name: ";
	cin >> filename;

	vector<string> words;

	try
	{
		words = load_words(filename);
	}
	catch (const FileNotFound e)
	{
		cout << e.message << '\n';
		cout << "You enterd: " << e.filename << ".\n";
		cout << "Program terminated...\n\n";
		return 0;
	}
	catch(...)
	{
		cout << "An unexpected error occured!\n\n";
		throw;
	}
	
	cout << words.size() << "Words: ";
	for (string word : words)
	{
		cout << word << ' ';
	}

	cout << endl << endl;
}
vector<string> load_words(string filename)
{
	vector<string> words;
	ifstream inputfile(filename);

	if (inputfile)
	{
		string word;
		while (inputfile >> word)
		{
			string new_word = "";
			for (char c: word)
			{
				if(c == '.' || c == ',')
				{continue;}// remove punctuation
				else if(isupper(c))
				{new_word += tolower(c);}//convert to lowercase
				else {new_word += c;}// charcter is fine
			}
			words.push_back(new_word);
		}
		inputfile.close();
		return words;		
	}
	else
	{
		FileNotFound error;
		error.message = "File not found";
		error.filename = filename;
		throw error;
	}

}
