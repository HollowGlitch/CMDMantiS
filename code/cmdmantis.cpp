#include <bitset>
#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iostream>
#include <limits>
#include <random>
#include <sstream>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>

using namespace std;
using namespace this_thread;
using namespace chrono;
using namespace filesystem;

string cmd_name;

string commands_for_help[] = {"help:              show all commands;",
                              "hex+num:           do from int hex",
                              "rd:                output random word;",
                              "mk+.dat_name+text: make .dat with text do you want;",
                              "exit:              exit from mantix;",
                              "rm+.dat_nam:       open .dat file and read;",
                              "hex*+hex:          enter hex in dec;",
                              "cls:               clear terminal;",
                              "gtch:              call glitch's;",
                              "dl+.dat_name:      delete dat;",
                              "asc+char:          do from char to int;",
                              "bits*16+int:       do from int to bits in 16 size;",
                              "bits*8+int:        do from int to bits in 8 size;",
                              "ps+old_ps+new_ps:  chage password;",
                              "usr+new_usr:     change username;"};

random_device rad;

mt19937 gen(rad());

void help(string, string, string) {
    for (string a : commands_for_help) {
        cout << a << endl;
    }
}

void hex_(string cmd1, string, string) {
    if (cmd1.empty()) {
        return;
    }
    long long int he = stoi(cmd1);
    cout << hex << he << dec << endl;
}

void rd(string, string, string) {
    string random_words[] = {"you good",  "thank for using CMDMantiS", "Linux", "Tux",
                             "CMDMantiS", "Have a good mood",          "5d0"};
    uniform_int_distribution<int> dstr(0, 6);
    short int word = dstr(gen);
    cout << random_words[word] << endl;
}
void mk(string cmd1, string cmd2, string cmd_m) {
    if (cmd1.empty()) {
        return;
    }
    if (cmd2.empty()) {
        return;
    }
    string name = cmd1;
    ofstream dat("./assets/data/" + name + ".dat");
    string dat_text = cmd_m.substr((4 + cmd1.length()), numeric_limits<streamsize>::max());
    if (dat_text.empty()) {
        cout << "text empty :(\n";
        return;
    }
    dat << dat_text;
    dat.close();
}
void ex(string, string, string) {
    cout << "Thank you for using CMDMantiS :)\n";
    exit(0);
}
void rm(string cmd1, string, string) {
    if (cmd1.empty()) {
        return;
    }
    string open_name = cmd1;
    ifstream buf("./assets/data/" + open_name + ".dat");
    if (buf.is_open()) {
        cout << buf.rdbuf() << endl;
        buf.close();
    }

    else {
        cout << "sorry can't find file :(\n";
    }
}
void hex_rev(string cmd1, string, string) {
    if (cmd1.empty()) {
        return;
    }
    string hex_value = cmd1;
    try {
        long long int dec_number = stoll(hex_value, nullptr, 16);
        cout << "dec: " << dec_number << endl;
    }

    catch (...) {
        cout << "cant do :( sorry user. Im too stupid. Also Im not enogh smart "
                "for it :(\n";
    }
}
void cls(string, string, string) {
    cout << "You: goodbye terminal\n";
    sleep_for(seconds(1));
    cout << "Terminal: goodbye user :(\n";
    sleep_for(seconds(2));
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}
void gtch(string, string, string) {
    string glitch_words[] = {
        "Go away i'm busy!", "Okay what do you want?", "Ohhhhh", "Hello I'm glitch :)",
        "What????",          "Hahahah, Ok sorry :)"};
    uniform_int_distribution<int> words(0, 5);
    short int gltch_wrd = words(gen);
    cout << glitch_words[gltch_wrd] << endl;
}
void dl(string cmd1, string, string) {
    if (cmd1.empty()) {
        return;
    }
    string dat_to_del = cmd1;
    path dat = "./assets/data/" + dat_to_del + ".dat";
    try {
        if (remove(dat)) {
            cout << "dat: " << "'" << dat_to_del << "'" << " was deleted\n";
        } else {
            cout << "file dat didn't deleted\n";
        }
    } catch (...) {
        cout << "what's wrong? file wasn't deleted\n";
    }
}
void asc(string cmd1, string, string) {
    try {
        if (cmd1.empty()) {
            return;
        }
        char asc_value = cmd1[0];
        cout << int(asc_value) << endl;
    } catch (...) {
        cout << "what's wrong\n";
    }
}
void bits_8(string cmd1, string, string) {
    try {
        if (cmd1.empty()) {
            return;
        }
        int bit_value = stoi(cmd1);
        bitset<8> bit_out(bit_value);
        cout << bit_out << endl;
    } catch (...) {
        cout << "what's wrong\n";
    }
}
void bits_16(string cmd1, string, string) {
    try {
        if (cmd1.empty()) {
            return;
        }
        int bit_value = stoi(cmd1);
        bitset<16> bit_out(bit_value);
        cout << bit_out << endl;
    } catch (...) {
        cout << "what's wrong\n";
    }
}
void ps(string cmd1, string cmd2, string) {
    string old_pass = cmd1;
    ifstream check("./assets/user/password.dat");
    string pass_check;
    getline(check, pass_check);
    check.close();
    if (pass_check == old_pass) {
        string new_pass = cmd2;
        path new_ps = "./assets/user/password.dat";
        if (new_pass.empty()) {
            cout << "new pass is empty :(\n";
            return;
        }
        remove(new_ps);
        ofstream create_pass("./assets/user/password.dat");
        create_pass << new_pass;
        create_pass.close();
    } else {
        cout << "password incorrect\n";
    }
}

void usnm(string cmd1, string, string) {
    if (cmd1.empty()) {
        return;
    }
    ofstream urnm("./assets/user/username.dat");
    urnm << cmd1;
    urnm.close();
}

void cicl() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}
void auth() {
    try {
        path pass = "./assets/user/password.dat";
        path user_ = "./assets/user/username.dat";
        if (exists(pass) and exists(user_)) {
            ifstream usr("./assets/user/username.dat");
            cout << usr.rdbuf();
            for (int i = 0; i < 3; i++) {
                ifstream ps("./assets/user/password.dat");
                string password;
                cout << " login: ";
                string psdw;
                getline(ps, psdw);
                cin >> password;
                cicl();
                if (password == psdw) {
                    ps.close();
                    break;
                } else {
                    cout << "login incorrect\n";
                    ps.close();
                    if (i == 2)
                        exit(0);
                }
            }
        } else {
            path dir = "./assets/user";
            create_directories(dir);
            create_directory("./assets/data");
            cout << "Create username: ";
            string uswd;
            cin >> uswd;
            cicl();
            ofstream uswr("./assets/user/username.dat");
            uswr << uswd;
            uswr.close();
            create_directory(dir);
            cout << "create password: ";
            string pswd;
            cin >> pswd;
            cicl();
            ofstream pswr("./assets/user/password.dat");
            pswr << pswd;
            pswr.close();
        }
    } catch (...) {
        cout << "what's wrong :(\n";
    }
}

void load() {
    string text_to_load = "CMDMant1S L0ading...";
    for (char i : text_to_load) {
        cout << i << flush;
        sleep_for(milliseconds(300));
    }
    cout << endl;
}

int main() {
    load();
    sleep_for(seconds(1));
    auth();
    unordered_map<string, function<void(string f, string s, string m)>> commands = {
        {"help", help}, {"hex", hex_},        {"rd", rd},         {"mk", mk},     {"exit", ex},
        {"rm", rm},     {"hex*", hex_rev},    {"cls", cls},       {"gtch", gtch}, {"dl", dl},
        {"asc", asc},   {"bits*16", bits_16}, {"bits*8", bits_8}, {"ps", ps},     {"usr", usnm}};
    while (true) {
        ifstream usr_name("./assets/user/username.dat");
        getline(usr_name, cmd_name);
        usr_name.close();
        string cmd_m, cmd, cmd1, cmd2;
        cout << cmd_name << "# ";
        getline(cin, cmd_m);
        istringstream commands_(cmd_m);
        commands_ >> cmd >> cmd1 >> cmd2;

        if (cmd.empty()) {
            continue;
        } else if (commands.find(cmd) != commands.end()) {
            commands[cmd](cmd1, cmd2, cmd_m);
        } else {
            cout << "CMDMantiS:" << "'" << cmd << "'"
                 << " command not found :(\nYou can enter <help>\n";
        }
    }
}
