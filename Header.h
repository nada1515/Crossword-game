#pragma once
#include <ctime>
#include <cstdlib>

namespace CrosswordGUI {

    using namespace System;
    using namespace System::Windows::Forms;
    using namespace System::Drawing;
    using namespace System::Collections::Generic;

    // Structure to store word, hint, and position
    public ref struct WordInfo {
        String^ Word;
        String^ Hint;
        int R; // Start Row
        int C; // Start Col
        bool Horizontal;

        // *** FIX: ADD EXPLICIT CONSTRUCTOR ***
        WordInfo(String^ w, String^ h, int r, int c, bool horizontal)
            : Word(w), Hint(h), R(r), C(c), Horizontal(horizontal) {}
    };

    public ref class MyForm : public Form
    {
    private:
        literal int N = 8;
        array<Label^, 2>^ grid;
        
        TextBox^ txtGuess;
        Button^ btnGuess;
        Button^ btnHint;
        Label^ lblHintText;

        List<WordInfo^>^ wordInfos;

    public:
        MyForm()
        {
            this->Text = "Crossword Game";
            this->Size = Drawing::Size(400, 550); // Increased height
            
            srand((unsigned)time(0));

            InitializeWordList(); 
            CreateGrid();
            PlaceWords();
            AddGameControls(); 
        }

    private:
        void InitializeWordList()
        {
            wordInfos = gcnew List<WordInfo^>();
            
            // *** FIX APPLIED HERE: USE THE NEW CONSTRUCTOR ***
            wordInfos->Add(gcnew WordInfo("apple", "A common red or green fruit.", 0, 0, false));
            wordInfos->Add(gcnew WordInfo("pear", "A green bell-shaped fruit.", 0, 0, false));
            wordInfos->Add(gcnew WordInfo("tree", "Large plant with a trunk.", 0, 0, false));
            wordInfos->Add(gcnew WordInfo("code", "Instructions for a computer.", 0, 0, false));
            wordInfos->Add(gcnew WordInfo("hello", "A common greeting.", 0, 0, false));
        }

        void CreateGrid()
        {
            grid = gcnew array<Label^, 2>(N, N);

            for (int r = 0; r < N; r++) {
                for (int c = 0; c < N; c++) {
                    Label^ lbl = gcnew Label();
                    lbl->Size = Drawing::Size(35, 35);
                    lbl->Location = Point(30 + c * 35, 30 + r * 35);
                    lbl->BorderStyle = BorderStyle::FixedSingle;
                    lbl->TextAlign = ContentAlignment::MiddleCenter;
                    lbl->Font = gcnew Drawing::Font("Arial", 12, FontStyle::Regular); 
                    lbl->Text = "";    

                    grid[r, c] = lbl;
                    this->Controls->Add(lbl);
                }
            }
        }

        void PlaceWords()
        {
            for each (WordInfo^ info in wordInfos)
            {
                int word_length = info->Word->Length;
                bool placed = false;

                for (int tries = 0; tries < 100 && !placed; tries++)
                {
                    bool horizontal = rand() % 2;
                    int r = rand() % N;
                    int c = rand() % N;

                    if (horizontal && c + word_length <= N)
                    {
                        if (CanPlaceWord(r, c, word_length, true)) {
                            PlaceWordOnGrid(r, c, info->Word, true);
                            info->R = r; info->C = c; info->Horizontal = true;
                            placed = true;
                        }
                    }

                    if (!horizontal && r + word_length <= N)
                    {
                        if (CanPlaceWord(r, c, word_length, false)) {
                            PlaceWordOnGrid(r, c, info->Word, false);
                            info->R = r; info->C = c; info->Horizontal = false;
                            placed = true;
                        }
                    }
                }
            }

            // Fill empty cells
            for (int r = 0; r < N; r++)
                for (int c = 0; c < N; c++)
                    if (grid[r, c]->Text == "")
                    {
                        Char random_char = (char)('a' + rand() % 26);
                        grid[r, c]->Text = random_char.ToString();
                        grid[r, c]->ForeColor = Color::Black; 
                        grid[r, c]->Font = gcnew Drawing::Font("Arial", 12, FontStyle::Regular); 
                    }
        }

        bool CanPlaceWord(int r, int c, int length, bool horizontal)
        {
            for (int i = 0; i < length; i++) {
                int curr_r = horizontal ? r : r + i;
                int curr_c = horizontal ? c + i : c;
                if (grid[curr_r, curr_c]->Text != "")
                    return false;
            }
            return true;
        }

        void PlaceWordOnGrid(int r, int c, String^ word, bool horizontal)
        {
            for (int i = 0; i < word->Length; i++) {
                int curr_r = horizontal ? r : r + i;
                int curr_c = horizontal ? c + i : c;
                grid[curr_r, curr_c]->Text = word[i].ToString();
                grid[curr_r, curr_c]->ForeColor = Color::Black; 
            }
        }

        void AddGameControls()
        {
            int startY = 30 + N * 35 + 20; 

            lblHintText = gcnew Label();
            lblHintText->Text = "Press HINT to see a clue.";
            lblHintText->Location = Point(30, startY);
            lblHintText->Size = Drawing::Size(300, 20);
            this->Controls->Add(lblHintText);

            btnHint = gcnew Button();
            btnHint->Text = "HINT";
            btnHint->Location = Point(30, startY + 30);
            btnHint->Size = Drawing::Size(70, 30);
            btnHint->Click += gcnew EventHandler(this, &MyForm::btnHint_Click);
            this->Controls->Add(btnHint);

            txtGuess = gcnew TextBox();
            txtGuess->Location = Point(110, startY + 30);
            txtGuess->Size = Drawing::Size(150, 30);
            this->Controls->Add(txtGuess);

            btnGuess = gcnew Button();
            btnGuess->Text = "GUESS";
            btnGuess->Location = Point(270, startY + 30);
            btnGuess->Size = Drawing::Size(70, 30);
            btnGuess->Click += gcnew EventHandler(this, &MyForm::btnGuess_Click);
            this->Controls->Add(btnGuess);
        }

        void btnHint_Click(Object^ sender, EventArgs^ e)
        {
            WordInfo^ unGuessedWord = nullptr;
            for each (WordInfo^ info in wordInfos) {
                // Check if the word is still Black (not guessed, which turns it Green)
                if (grid[info->R, info->C]->ForeColor == Color::Black) { 
                    unGuessedWord = info;
                    break;
                }
            }

            if (unGuessedWord != nullptr) {
                lblHintText->Text = "Hint: " + unGuessedWord->Hint;
            } else {
                lblHintText->Text = "All words have been found! Congratulations!";
            }
        }

        void btnGuess_Click(Object^ sender, EventArgs^ e)
        {
            String^ userGuess = txtGuess->Text->ToLower()->Trim();
            bool found = false;

            for each (WordInfo^ info in wordInfos) {
                // Check if the word is currently Black (not guessed)
                if (grid[info->R, info->C]->ForeColor == Color::Black && info->Word == userGuess) {
                    found = true;
                    HighlightWord(info, Color::Green); // Mark word as found
                    lblHintText->Text = "Correct! You found '" + info->Word + "'.";
                    break;
                }
            }

            if (!found) {
                lblHintText->Text = "Incorrect guess or word already found. Try again.";
            }

            txtGuess->Text = ""; 
        }

        void HighlightWord(WordInfo^ info, Color color)
        {
            for (int i = 0; i < info->Word->Length; i++) {
                int r = info->Horizontal ? info->R : info->R + i;
                int c = info->Horizontal ? info->C + i : info->C;
                grid[r, c]->ForeColor = color;
            }
        }

    };

}