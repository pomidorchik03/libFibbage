#include "Submission.h"

Submission::Submission() {}

Submission::Submission(const int submissionId, const std::string submissionText, const int authorId) : submissionId_(submissionId), submissionText_(submissionText), authorId_(authorId), voterIds_() {}

void Submission::AddVoterId(const int voterId)
{
    voterIds_.push_back(voterId);
}

int Submission::GetSubmissionId() const
{
    return submissionId_;
}

void Submission::SetSubmissionId(int submissionId)
{
    submissionId_ = submissionId;
}

std::string Submission::GetSubmissionText() const
{
    return submissionText_;
}
void Submission::SetSubmissionText(const std::string submissionText)
{
    submissionText_ = submissionText;
}

int Submission::GetAuthorId() const
{
    return authorId_;
}
void Submission::SetAuthorId(const int authorId)
{
    authorId_ = authorId;
}

std::vector<int> Submission::GetVoterIds() const
{
    return voterIds_;
}
void Submission::SetVoterIds(const std::vector<int> voterIds)
{
    voterIds_ = voterIds;
}

