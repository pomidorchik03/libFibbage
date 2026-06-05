#include "QuestionManager.h"

QuestionManager::QuestionManager(std::string path) : DBM_(path) {}

std::optional<Question> QuestionManager::GetRandomQuestion() 
{
    vvs raw_rows = DBM_.SelectTool("SELECT * FROM question "
                                    "WHERE topic_id = 1 "
                                    "ORDER BY RANDOM() "
                                    "LIMIT 1;", {});

    return MakeQuestion(raw_rows[0]);
}
std::optional<Question> QuestionManager::GetQuestion(const int& question_id)
{
    vvs raw_rows = DBM_.SelectTool("SELECT * FROM question "
                                    "WHERE question_id = ?;", {std::to_string(question_id)});
    
    return MakeQuestion(raw_rows[0]);
}
std::optional<std::string> QuestionManager::GetRandomHelperQuestion(const int& question_id)
{
    vvs raw_rows = DBM_.SelectTool("SELECT question_helpers FROM question "
                                    "WHERE question_id = ?", {std::to_string(question_id)});

    std::stringstream str_s(raw_rows[0][0]);
    
    std::string item;
    std::vector<std::string> items;
    while (std::getline(str_s, item, '|'))
    {
        if (!item.empty())
        {
            items.push_back(item);
        }
    }
    if (!items.empty())
    {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> distr(0, items.size() - 1);

        int randomIndex = distr(gen);
        std::string random_helper = items[randomIndex];

        return random_helper;
    }
    return "";
}

std::vector<Question> QuestionManager::GetTopicQuestions(const int& topic_id)
{
    std::vector<Question> result = {};
    vvs raw_rows = DBM_.SelectTool("SELECT * FROM question "
                                   "WHERE topic_id = ?;", {std::to_string(topic_id)});
    
    std::optional<Question> q;
    for (const vs& raw_row : raw_rows)
    {
        q = MakeQuestion(raw_row);
        if (q.has_value())
        {
            result.push_back(q.value());
        }
    }
    
    return result;
}
vs QuestionManager::GetAllTopics()
{
    vs result = {};
    vvs raw_rows = DBM_.SelectTool("SELECT topic_name FROM topic;", {});

    std::string topic_name = "";
    for (const vs& raw_row : raw_rows)
    {
        result.push_back(raw_row[0]);
    }

    return result;
}

std::optional<std::string> QuestionManager::GetTopicName(const int& topic_id)
{
    vvs raw_rows = DBM_.SelectTool("SELECT topic_name FROM topic "
                                   "WHERE topic_id = ?;", {std::to_string(topic_id)});

    if (raw_rows.empty() || raw_rows[0].empty())
    {
        std::cerr << "[QuestionManager::GetTopicName] Error: Topic with ID " << topic_id << " not found in database.\n";
        return std::nullopt;
    }
    return raw_rows[0][0];
}
std::optional<int> QuestionManager::GetTopicId(const std::string& topic_name)
{
    vvs raw_rows = DBM_.SelectTool("SELECT topic_id FROM Topic " 
                                       "WHERE topic_name = ?;", {topic_name});

    if (raw_rows.empty() || raw_rows[0].empty())
    {
        std::cerr << "[QuestionManager::GetTopicId] Error: Topic with name " << topic_name << " not found in database.\n";
        return -1;
    }   

    return std::stoi(raw_rows[0][0]);
}

void QuestionManager::EditTopic(const int& topic_id, const std::string& topic_name)
{
    int check_changes = DBM_.EditTable("UPDATE topic "
                                       "SET topic_name = ? "
                                       "WHERE topic_id = ?;", {topic_name, std::to_string(topic_id)});
    
    if (check_changes == 0)
    {
        std::cerr << "[QuestionManager::EditTopic] Error: Topic with ID " << topic_id << " not found in database.\n";
    }
}
void QuestionManager::EditQuestion(const int& question_id, const int& topic_id, const std::string& question_text, const std::string& question_answer, const vs& question_helpers)
{
    std::string helpers_line = MakeLineHelpers(question_helpers);
    int check_changes = DBM_.EditTable("UPDATE question "
                   "SET topic_id = ?, question_text = ?, question_answer = ?, question_helpers = ?"
                   "WHERE question_id = ?;", {std::to_string(topic_id), question_text, question_answer, helpers_line, std::to_string(question_id)});
    
    if (check_changes == 0)
    {
        std::cerr << "[QuestionManager::EditTopic] Error: Question with ID " << question_id << " not found in database.\n";
    }
}

void QuestionManager::AddTopic(const std::string& topic_name)
{
    DBM_.EditTable("INSERT INTO topic (topic_name) "
                        "VALUES (?);", {topic_name});
}
void QuestionManager::AddQuestion(const int& topic_id, const std::string& question_text, const std::string& question_answer, const vs& question_helpers)
{
    std::string helpers_line = MakeLineHelpers(question_helpers);
    
    DBM_.EditTable("INSERT INTO question (topic_id, question_text, question_answer, question_helpers) "
                        "VALUES (?, ?, ?, ?);", {std::to_string(topic_id), question_text, question_answer, helpers_line});
}

void QuestionManager::DeleteTopic(const int& topic_id)
{
    int check_changes = DBM_.EditTable("DELETE FROM topic "
                   "WHERE topic_id = ?;", {std::to_string(topic_id)});
    if (check_changes == 0)
    {
        std::cerr << "[QuestionManager::DeleteTopic] Error: Topic with ID " << topic_id << " not found in database.\n";
    }
}
void QuestionManager::DeleteQuestion(const int& question_id)
{
    int check_changes = DBM_.EditTable("DELETE FROM question "
                   "WHERE question_id = ?;", {std::to_string(question_id)});

    if (check_changes == 0)
    {
        std::cerr << "[QuestionManager::DeleteQuestion] Error: Question with ID " << question_id << " not found in database.\n";
    }
}



std::optional<Question> QuestionManager::MakeQuestion(const vs& raw_row)
{
    if (raw_row.empty())
    {
        std::cerr << "[Question::MakeQuestion] Error: raw_row is empty.\n";
        return std::nullopt;
    }

    int question_id = std::stoi(raw_row[0]);
    std::string question_text = raw_row[2];
    std::string question_answer = raw_row[3];
    vs question_helpers = {};

    std::istringstream stream(raw_row[4]);
    std::string helper;
    while (std::getline(stream, helper, '|'))
    {
        if (!helper.empty())
        {
            question_helpers.push_back(helper);
        }
    }

    Question q = {question_id, question_text, question_answer, question_helpers};
    
    return q;
}

std::string QuestionManager::MakeLineHelpers(const vs& helpers)
{
    std::string helpers_line = helpers[0];
    for (int i = 1; i < helpers.size(); ++i)
    {
        helpers_line = helpers_line + "|" + helpers[i];
    }
    std::cout << helpers_line << "\n";
    return helpers_line;
}