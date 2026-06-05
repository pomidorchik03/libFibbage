#pragma once

#define vs std::vector<std::string>
#define vvs std::vector<std::vector<std::string>>

#include <tuple>
#include <string>
#include <vector>
#include <sstream>
#include <optional>
#include <random>
#include "DataBaseManager.h"
#include "Question.h"


#include <iostream>

class QuestionManager
{
private:
    DBManager DBM_;
public:
    QuestionManager(std::string path);
    ~QuestionManager() = default;

    std::optional<Question> GetRandomQuestion();
    std::optional<Question> GetQuestion(const int& question_id);
    std::optional<std::string> GetRandomHelperQuestion(const int& question_id);
    std::vector<Question> GetTopicQuestions(const int& topic_id);
    vs GetAllTopics();
    std::optional<std::string> GetTopicName(const int& topic_id);
    std::optional<int> GetTopicId(const std::string& topic_name);
    void EditTopic(const int& topic_id, const std::string& topic_name);
    void EditQuestion(const int& question_id, const int& topic_id, const std::string& question_text, const std::string& question_answer, const vs& question_helpers);
    void AddTopic(const std::string& topic_name);
    void AddQuestion(const int& topic_id, const std::string& question_text, const std::string& question_asnwer, const vs& question_helpers);
    void DeleteTopic(const int& topic_id);
    void DeleteQuestion(const int& question_id);

private:
    std::optional<Question> MakeQuestion(const vs& raw_rows);
    std::string MakeLineHelpers(const vs& helpers);
};