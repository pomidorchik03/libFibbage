#pragma once

#include <string>

class Player 
{
private:
    int playerId_;
    std::string playerName_;
    int playerScore_;
    int playerIncScore_;
    bool usedHelper_;
public:
    Player(const int playerId,const  std::string playerName);
    ~Player() = default;

    void IncrementScore(const int points);
    void IncrementIncScore(const int points);

    int GetPlayerId() const;
    void SetPlayerId(const int playerId);

    std::string GetPlayerName() const;
    void SetPlayerName(const std::string playerName);

    int GetPlayerScore() const;
    void SetPlayerScore(const int playerScore);

    int GetPlayerIncScore() const;
    void SetPlayerIncScore(const int playerIncScore);

    bool GetPlayerUsedHelper() const;
    void SetPlayerUsedHelper(const bool playerUsedHepler);
};