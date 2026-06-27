#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <functional>
#include <vector>

using namespace std;


// ---------------- HASH ----------------

string generateHash(string data)
{
    hash<string> hasher;
    size_t value = hasher(data);

    stringstream ss;
    ss << value;
    return ss.str();
}


// ---------------- FILE HELPERS ----------------

string readFile(string filename)
{
    ifstream file(filename);

    if (!file)
        return "";

    string content, line;

    while (getline(file, line))
        content += line + "\n";

    return content;
}

bool fileExists(string filename)
{
    ifstream file(filename);
    return file.good();
}


// ---------------- MINI GIT ----------------

class MiniGit
{
public:

    void init()
    {
        system("mkdir .minigit");
        system("mkdir .minigit\\objects");

        ofstream index(".minigit/index"); // staging file

        cout << "Repository initialized\n";
    }


    void add(string filename)
    {
        if (!fileExists(filename))
        {
            cout << "File not found\n";
            return;
        }

        string content = readFile(filename);
        string hash = generateHash(content);

        // store object (snapshot)
        ofstream obj(".minigit/objects/" + hash);
        obj << content;
        obj.close();

        // append to staging area
        ofstream index(".minigit/index", ios::app);
        index << filename << " " << hash << "\n";
        index.close();

        cout << "Added: " << filename << endl;
    }


    void commit(string message)
    {
        ifstream index(".minigit/index");

        if (!index)
        {
            cout << "Nothing to commit\n";
            return;
        }

        vector<pair<string,string>> files;
        string filename, hash;

        string combined;

        while (index >> filename >> hash)
        {
            files.push_back({filename, hash});
            combined += filename + hash;
        }

        string commitID = generateHash(message + combined);

        ofstream commitFile(".minigit/commits", ios::app);

        commitFile << "Commit ID: " << commitID << "\n";
        commitFile << "Message: " << message << "\n";

        for (auto &f : files)
        {
            commitFile << "File: " << f.first << "\n";
            commitFile << "Hash: " << f.second << "\n";
        }

        commitFile << "----------------------\n\n";

        commitFile.close();

        cout << "Commit successful. ID: " << commitID << endl;

        // clear staging area
        ofstream clearIndex(".minigit/index");
        clearIndex.close();
    }


    void log()
    {
        ifstream file(".minigit/commits");

        if (!file)
        {
            cout << "No commits found\n";
            return;
        }

        string line;

        while (getline(file, line))
            cout << line << endl;
    }


    void checkout(string commitID)
    {
        ifstream file(".minigit/commits");

        if (!file)
        {
            cout << "No commits found\n";
            return;
        }

        string line;
        bool found = false;

        string filename, hash;

        while (getline(file, line))
        {
            if (line.find("Commit ID: " + commitID) != string::npos)
            {
                found = true;
                cout << "Restoring commit...\n";
            }

            if (found)
            {
                if (line.find("File: ") == 0)
                {
                    filename = line.substr(6);
                }

                if (line.find("Hash: ") == 0)
                {
                    hash = line.substr(6);

                    ifstream obj(".minigit/objects/" + hash);

                    if (obj)
                    {
                        string content, temp;

                        while (getline(obj, temp))
                            content += temp + "\n";

                        ofstream out(filename);
                        out << content;

                        cout << "Restored: " << filename << endl;
                    }
                }

                if (line == "----------------------")
                    break;
            }
        }

        if (!found)
            cout << "Commit not found\n";
    }
};


// ---------------- MAIN ----------------

int main(int argc, char* argv[])
{
    MiniGit git;

    if (argc < 2)
    {
        cout << "Commands: init | add | commit | log | checkout\n";
        return 0;
    }

    string command = argv[1];

    if (command == "init")
    {
        git.init();
    }
    else if (command == "add")
    {
        if (argc < 3)
        {
            cout << "Usage: add <filename>\n";
            return 0;
        }
        git.add(argv[2]);
    }
    else if (command == "commit")
    {
        if (argc < 3)
        {
            cout << "Usage: commit <message>\n";
            return 0;
        }
        git.commit(argv[2]);
    }
    else if (command == "log")
    {
        git.log();
    }
    else if (command == "checkout")
    {
        if (argc < 3)
        {
            cout << "Usage: checkout <commit-id>\n";
            return 0;
        }
        git.checkout(argv[2]);
    }
    else
    {
        cout << "Invalid command\n";
    }

    return 0;
}