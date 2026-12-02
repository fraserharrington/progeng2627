#include <vector>
#include <string>
#include <iostream>

std::string get_col(std::vector<std::string> grid, int col) {
    std::string out;
    for(int i = 0; i < grid.size(); i++) {
        out.push_back(grid[i][col]);
    }
    return out;
}

void create_solution_grid(const std::vector<std::string>& grid, 
    std::vector<std::string>& solution
) {
    std::string hash;
    for(int i = 0; i < grid[0].size(); i++) {
        hash.push_back('#');
    }

    for(int j = 0; j < grid.size(); j++) {
        solution.push_back(hash);
    }
}

void edit_solution_grid(std::vector<std::string>& solution, 
    const std::string& word,
    int row, // first letter row
    int col, // first letter col
    bool horizontal ) { // if false edit vertically
    if(horizontal) {
        for(int i = 0; i < word.size(); i++) {
            solution[row][col + i] = word[i];
        }
    } else {
        for(int i = 0; i < word.size(); i++) {
            solution[row + i][col] = word[i];
        }
    }
}

void remove_found_word(const std::string& word, std::vector<std::string>& not_found) {
    std::vector<std::string> new_not_found;
    for(int i = 0; i < not_found.size(); i++) {
        if (!(not_found[i] == word)) {
            new_not_found.push_back(not_found[i]);
        }
    }
    not_found = new_not_found;
}

bool find_word_in_string(const std::string& string, const std::string& word, int& pos) {
    int index = 0; // index of word to be searched for
    for(int i = 0; i <= string.size(); i++) {
        if (string[i] == word[index]) {
            index++;
        } else {
            index = 0;
        }

        if(index == word.size()) { // this will occur if index[word.size() - 1] is found
            pos = i - word.size() + 1; // position of starting letter
            return true;
        }
    }
    return false;
}

void find_words(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
) {
    not_found = words; /* as I will be adding words to the solution as I find them, 
    I want to mark them as found at the same time. This can be done by removing from not_found = words */

    create_solution_grid(grid, solution);

    int pos; // refers to an x or y coordinate for edit_solution_grid() depending on which sweep

    // For each word
    for(int i = 0; i < words.size(); i++) {

        // sweep the rows
        for(int j = 0; j < grid.size(); j++) {
            if(find_word_in_string(grid[j], words[i], pos)) {
                remove_found_word(words[i], not_found);
                edit_solution_grid(solution, words[i], j, pos, true);
            }
        }
        
        // sweep the cols
        for(int j = 0; j < grid[0].size(); j++) {
            std::string col = get_col(grid, j);
            if(find_word_in_string(col, words[i], pos)) {
                remove_found_word(words[i], not_found);
                edit_solution_grid(solution, words[i], pos, j, false);
            }
        }
    }
}

int main(){

    std::vector<std::string> grid = {
        "xappleg",
        "dzeazkg",
        "zwazzbx",
        "dxnqzoy",
        "qyueytp",
        "pythtyg"
    };

    std::vector<std::string> words = {"peanut", "bot", "mango", "apple", "cinnamon"};
    std::vector<std::string> solution;
    std::vector<std::string> not_found;

    find_words(grid, words, solution, not_found); 

    std::vector<std::string> expected_solution = {
        "#apple#",
        "##e####",
        "##a##b#",
        "##n##o#",
        "##u##t#",
        "##t####"
    };

    std::vector<std::string> expected_not_found = {"mango", "cinnamon"};

    if( (solution == expected_solution) && (not_found == expected_not_found) ){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }

}