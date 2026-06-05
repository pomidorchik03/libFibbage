#include "Question.h"

Question::Question() {}

Question::Question(const int& id, const std::string& text, const std::string& answer, const vs& helpers) : id_(id), text_(text), answer_(answer), helpers_(helpers) {}

void Question::SetId(const int& id)
{
    id_ = id;
}

int Question::GetId() const
{
    return id_;
}

void Question::SetText(const std::string& text)
{
    text_ = text;
}

std::string Question::GetText() const
{
    return text_;
}

void Question::SetAnswer(const std::string& answer)
{
    answer_ = answer;
}

std::string Question::GetAnswer() const
{
    return answer_;
}

void Question::SetHelpers(const vs& helpers)
{
    helpers_ = helpers_;
}

vs Question::GetHelpers() const
{
    return helpers_;
}

void Question::Print() const
{
    int n = helpers_.size();
    std::cout << id_ << " " << text_ << " " << answer_ << " "; 
    for (int i = 0; i < n - 1; i++)
    {
        std::cout << helpers_[i] << "|";
    }
    std::cout << helpers_[n - 1] << "\n";
}

std::string Question::GetRandomHelper() const
{
    if (!helpers_.empty())
    {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> distr(0, helpers_.size() - 1);

        int randomIndex = distr(gen);
        std::string random_helper = helpers_[randomIndex];

        return random_helper;
    }
    std::cerr << "[Question::GetRandomHelper] Helpers is empty\n";
    return "";
}