#include "Player.h"

Player::Player(const int playerId,const std::string playerName) : playerId_(playerId), playerName_(playerName), playerScore_(0), playerIncScore_(0) {}

void Player::IncrementScore(const int points)
{
    playerScore_ += points;
}

void Player::IncrementIncScore(const int points)
{
    playerIncScore_ += points;
}

int Player::GetPlayerId() const
{
    return playerId_;
}

void Player::SetPlayerId(const int playerId)
{
    playerId_ = playerId;
}

std::string Player::GetPlayerName() const
{
    return playerName_;
}

void Player::SetPlayerName(const std::string playerName)
{
    playerName_ = playerName;
}

int Player::GetPlayerScore() const
{
    return playerScore_;
}

void Player::SetPlayerScore(const int playerScore)
{
    playerScore_ = playerScore;
}

int Player::GetPlayerIncScore() const
{
    return playerIncScore_;
}

void Player::SetPlayerIncScore(const int playerIncScore)
{
    playerIncScore_ = playerIncScore_;
}

bool Player::GetPlayerUsedHelper() const
{
    return usedHelper_;
}

void Player::SetPlayerUsedHelper(const bool playerUsedHepler)
{
    usedHelper_ = playerUsedHepler;
}