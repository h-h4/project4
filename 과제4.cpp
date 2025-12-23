#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <limits> 
#include <cstdlib> 

void WaitForKey() {
    std::cout << "\n(엔터를 누르면 메뉴로 돌아갑니다...)";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();
}

class PotionRecipe {
public:
    std::string potionName;
    std::vector<std::string> ingredients;
    int stock;

    PotionRecipe(const std::string& name, const std::vector<std::string>& ingredients)
        : potionName(name), ingredients(ingredients), stock(3) {
    }
};

class AlchemyWorkshop {
private:
    std::vector<PotionRecipe> recipes;

public:
    void addRecipe(const std::string& name, const std::vector<std::string>& ingredients) {
        recipes.push_back(PotionRecipe(name, ingredients));
        std::cout << ">> 새로운 레시피 '" << name << "'이(가) 추가되었습니다. (초기 재고: 3)" << std::endl;
    }

    void displayAllRecipes() const {
        if (recipes.empty()) {
            std::cout << "아직 등록된 레시피가 없습니다." << std::endl;
            return;
        }
        std::cout << "\n--- [ 전체 레시피 및 재고 목록 ] ---" << std::endl;
        for (const auto& recipe : recipes) {
            std::cout << "- 물약: " << recipe.potionName << " [재고: " << recipe.stock << "/3]" << std::endl;
            std::cout << "  > 재료: ";
            for (size_t i = 0; i < recipe.ingredients.size(); ++i) {
                std::cout << recipe.ingredients[i] << (i < recipe.ingredients.size() - 1 ? ", " : "");
            }
            std::cout << std::endl;
        }
    }

    void searchByName(const std::string& name) {
        for (const auto& recipe : recipes) {
            if (recipe.potionName == name) {
                std::cout << "[검색 결과] 물약: " << recipe.potionName << ", 재고: " << recipe.stock << std::endl;
                return;
            }
        }
        std::cout << ">> '" << name << "' 물약을 찾을 수 없습니다." << std::endl;
    }

    void searchByIngredient(const std::string& ingredient) {
        bool found = false;
        std::cout << "[재료 '" << ingredient << "' 포함 레시피]" << std::endl;
        for (const auto& recipe : recipes) {
            if (std::find(recipe.ingredients.begin(), recipe.ingredients.end(), ingredient) != recipe.ingredients.end()) {
                std::cout << "- " << recipe.potionName << std::endl;
                found = true;
            }
        }
        if (!found) std::cout << ">> 해당 재료를 사용하는 레시피가 없습니다." << std::endl;
    }

    void givePotion(const std::string& name) {
        for (auto& recipe : recipes) {
            if (recipe.potionName == name) {
                if (recipe.stock > 0) {
                    recipe.stock--;
                    std::cout << ">> '" << name << "' 지급 완료! (남은 재고: " << recipe.stock << ")" << std::endl;
                }
                else {
                    std::cout << ">> 재고가 부족하여 지급할 수 없습니다." << std::endl;
                }
                return;
            }
        }
        std::cout << ">> 존재하지 않는 물약 이름입니다." << std::endl;
    }

    void returnBottle(const std::string& name) {
        for (auto& recipe : recipes) {
            if (recipe.potionName == name) {
                if (recipe.stock < 3) {
                    recipe.stock++;
                    std::cout << ">> 공병 반환 완료! (현재 재고: " << recipe.stock << ")" << std::endl;
                }
                else {
                    std::cout << ">> 재고가 이미 가득 차 있습니다 (최대 3개)." << std::endl;
                }
                return;
            }
        }
        std::cout << ">> 등록되지 않은 물약의 공병입니다." << std::endl;
    }
};

int main() {
    AlchemyWorkshop myWorkshop;
    int choice;

    while (true) {
        system("cls");
        std::cout << "\n 연금술 공방 관리 시스템" << std::endl;
        std::cout << "1. 레시피 추가  2. 모든 레시피 출력  3. 이름 검색" << std::endl;
        std::cout << "4. 재료 검색    5. 물약 지급        6. 공병 반환  7. 종료" << std::endl;
        std::cout << "선택: ";
        std::cin >> choice;

        if (std::cin.fail()) {
            std::cin.clear(); std::cin.ignore(10000, '\n'); continue;
        }
        std::cin.ignore(10000, '\n');

        if (choice == 1) {
            std::string name, ing;
            std::vector<std::string> ings;
            std::cout << "물약 이름: "; std::getline(std::cin, name);
            while (true) {
                std::cout << "재료 입력 ('끝' 입력 시 종료): "; std::getline(std::cin, ing);
                if (ing == "끝") break;
                ings.push_back(ing);
            }
            if (!ings.empty()) myWorkshop.addRecipe(name, ings);
        }
        else if (choice == 2) myWorkshop.displayAllRecipes();
        else if (choice == 3) {
            std::string name; std::cout << "검색할 이름: "; std::getline(std::cin, name);
            myWorkshop.searchByName(name);
        }
        else if (choice == 4) {
            std::string ing; std::cout << "검색할 재료: "; std::getline(std::cin, ing);
            myWorkshop.searchByIngredient(ing);
        }
        else if (choice == 5) {
            std::string name; std::cout << "지급할 물약 이름: "; std::getline(std::cin, name);
            myWorkshop.givePotion(name);
        }
        else if (choice == 6) {
            std::string name; std::cout << "반환할 공병 이름: "; std::getline(std::cin, name);
            myWorkshop.returnBottle(name);
        }
        else if (choice == 7) break;

        WaitForKey();
    }
    return 0;
}