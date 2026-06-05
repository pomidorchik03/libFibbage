#pragma once

#define vs std::vector<std::string> 

#include <string>
#include <vector>
#include <iostream>
#include <sstream>
#include <random>

class Question
{
private:
    int id_;
    std::string text_;
    std::string answer_;
    std::vector<std::string> helpers_;
public:
    Question();
    Question(const int& id, const std::string& text, const std::string& answer, const vs& helpers);
    ~Question() = default;

    void SetId(const int& id);
    int GetId() const;
    void SetText(const std::string& text);
    std::string GetText() const;
    void SetAnswer(const std::string& asnwer);
    std::string GetAnswer() const;
    void SetHelpers(const vs& helpers);
    vs GetHelpers() const;
    std::string GetRandomHelper() const;

    void Print() const;
};