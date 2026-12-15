#include <bitset>
#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <limits>
#include <random>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

using namespace std;
using namespace this_thread;
using namespace chrono;
using namespace filesystem;

void cicl() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}
void auth() {
    try {
        path pass = "./ps/password.dat";
        if (exists(pass)) {
            for (int i = 0; i < 3; i++) {
                ifstream ps("./ps/password.dat");
                string password;
                cout << "login: ";
                string psdw;
                getline(ps, psdw);
                cin >> password;
                cicl();
                if (password == psdw) {
                    cout << "Logined :)\n";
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
            path dir = "./ps";
            create_directory(dir);
            cout << "create password: ";
            string pswd;
            cin >> pswd;
            cicl();
            ofstream pswr("./ps/password.dat");
            pswr << pswd;
            pswr.close();
        }
    } catch (...) {
        cout << "what's wrong :(\n";
    }
}

void load() {
    string text_to_load = "CMDMAnt1S L0ading...";
    for (char i : text_to_load) {
        cout << i << flush;
        sleep_for(milliseconds(300));
    }
    cout << endl;
}
random_device rd;

mt19937 gen(rd());

int main() {
    string commands[] = {"help:              show all commands;",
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
                         "ps+old_ps+new_ps:  chage password;"};
    load();
    sleep_for(seconds(2));
    auth();
    while (true) {
        string cmd_m, cmd, cmd1, cmd2, cmd3;
        cout << "shad^< ";
        getline(cin, cmd_m);
        istringstream commands_(cmd_m);
        commands_ >> cmd >> cmd1 >> cmd2 >> cmd3;
        if (cmd == "help") {
            for (string a : commands) {
                cout << a << endl;
            }

        }

        else if (cmd.empty()) {
            continue;
        }

        else if (cmd == "hex") {
            if (cmd1.empty()) {
                continue;
            }
            long long int he = stoi(cmd1);
            cout << hex << he << dec << endl;
        }

        else if (cmd == "rd") {
            string random_words[] = {"you good",  "thank for using CMDMantiS", "Linux", "Tux",
                                     "CMDMantiS", "Have a good mood",          "5d0"};
            uniform_int_distribution<int> dstr(0, 6);
            short int word = dstr(gen);
            cout << random_words[word] << endl;
        }

        else if (cmd == "mk") {
            if (cmd1.empty()) {
                continue;
            }
            if (cmd2.empty()) {
                continue;
            }
            string name = cmd1;
            ofstream dat(name + ".dat");
            string dat_text = cmd_m.substr((4 + cmd1.length()), numeric_limits<streamsize>::max());
            if (dat_text.empty()) {
                cout << "text empty :(\n";
                continue;
            }
            dat << dat_text;
            dat.close();
        }

        else if (cmd == "exit") {
            cout << "goodbye. Thank you for using CMDMantiS :)\n";
            return 0;
        }

        else if (cmd == "rm") {
            if (cmd1.empty()) {
                continue;
            }
            string open_name = cmd1;
            ifstream buf(open_name + ".dat");
            if (buf.is_open()) {
                cout << buf.rdbuf() << endl;
                buf.close();
            }

            else {
                cout << "sorry can't find file :(\n";
            }

        }

        else if (cmd == "hex*") {
            if (cmd1.empty()) {
                continue;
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

        else if (cmd == "cls") {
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

        else if (cmd == "gtch") {
            string glitch_words[] = {
                "Go away i'm busy!", "Okay what do you want?", "Ohhhhh", "Hello I'm glitch :)",
                "What????",          "Hahahah, Ok sorry :)"};
            uniform_int_distribution<int> words(0, 5);
            short int gltch_wrd = words(gen);
            cout << glitch_words[gltch_wrd] << endl;
        }

        else if (cmd == "dl") {
            if (cmd1.empty()) {
                continue;
            }
            string dat_to_del = cmd1;
            path dat = dat_to_del + ".dat";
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

        else if (cmd == "asc") {
            if (cmd1.empty()) {
                continue;
            }
            char asc_value = cmd1[0];
            cout << int(asc_value) << endl;
        }

        else if (cmd == "bits*16") {
            if (cmd1.empty()) {
                continue;
            }
            int bit_value = stoi(cmd1);
            bitset<16> bit_out(bit_value);
            cout << bit_out << endl;
        }

        else if (cmd == "bits*8") {
            if (cmd1.empty()) {
                continue;
            }
            int bit_value = stoi(cmd1);
            bitset<8> bit_out(bit_value);
            cout << bit_out << endl;
        }

        else if (cmd == "ps") {
            string old_pass = cmd1;
            ifstream check("./ps/password.dat");
            string pass_check;
            getline(check, pass_check);
            check.close();
            if (pass_check == old_pass) {
                string new_pass = cmd2;
                path new_ps = "./ps/password.dat";
                if (new_pass.empty()) {
                    cout << "new pass is empty :(\n";
                    continue;
                }
                remove(new_ps);
                ofstream create_pass("./ps/password.dat");
                create_pass << new_pass;
                create_pass.close();
            } else {
                cout << "password incorrect\n";
            }
        }

        else {
            cout << "CMDMantiS:" << "'" << cmd << "'"
                 << " command not found :(\nYou can enter <help>\n";
        }
    }
}
