#pragma once

#include <string>
#include <vector>

class Submission
{
private:
    int submissionId_;
    std::string submissionText_;
    int authorId_;
    std::vector<int> voterIds_;
public:
    Submission();
    Submission(const int submissionId, const std::string submissionText, const int authorId);
    ~Submission() = default;

    void AddVoterId(const int voterId);

    int GetSubmissionId() const;
    void SetSubmissionId(int submissionId);

    std::string GetSubmissionText() const;
    void SetSubmissionText(const std::string submissionText);

    int GetAuthorId() const;
    void SetAuthorId(const int authodId);

    std::vector<int> GetVoterIds() const; 
    void SetVoterIds(const std::vector<int> voterIds);
};
