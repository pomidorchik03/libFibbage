#pragma once

#include <iostream>
#include <vector>
#include <tuple>
#include <memory>
#include <stdexcept>
#include "Player.h"
#include "Submission.h"
#include "GameLibrary.h"
#include "CONFIG.h"
#include "QuestionManager.h"

class GameSession
{
private:
    std::vector<std::unique_ptr<Player>> players_ = {};
    int currentPhase_ = 4; // 0 - ответы игроков, 1 - выборы игроков, 2 - вывод результатов, 3 - конец игры, 4 - ожидание игроков
    int countQuestion_ = 0;
    int round_ = 1;
    int nextSubmissionId_ = 1;
    int countVotes_ = 0;
    Question currentQuestion_;
    std::vector<Submission> roundSubmission_ = {};
public: 
    QuestionManager QM_;
public:
    GameSession(std::string db_path);    
    ~GameSession() = default;

    void ProcessPlayerInput(const int playerId, const PlayerAction playerAction);
    void SwitchRoundPhase();
    std::vector<std::tuple<int, int, int>> CalculateScores(); // playerId, newScore, +score
    void RestartGame();

    void AddPlayer(std::unique_ptr<Player> player);
    void RemovePlayer(int playerId);
    std::vector<Player*> GetPlayers() const;
    void SetPhase(int phase);
    int GetPhase() const;
    void AddSubmission(Submission submission);
    void SetSubmission(std::vector<Submission> submission);
    std::vector<Submission> GetSubmissions() const;
    std::vector<VoteOption> GetVoteOption() const;
    void IncRound();
    void SetRound(int round);
    int GetRound() const;
    bool FindIdSubmission(int playerId);
    Question GetQuestion();
    void SetQuestion(const Question question);
    Player* FindPlayerId(int playerId);

    private:
    Submission* FindPlayerSubmission(int playerId);
    Submission* FindSubmission(int playerId);
};