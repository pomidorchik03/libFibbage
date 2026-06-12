#pragma once

#include <string>

enum class ActionType
{
    Connetion,
    Rename,
    SubmitBluff,
    UseHelper,
    SubmitVote,
    Disconnect,
};

struct PlayerAction
{
    ActionType Type;
    std::string Text;
};

struct VoteOption
{
    int SubmissionId;
    std::string Text;
};