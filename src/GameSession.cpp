#include "GameSession.h"


GameSession::GameSession(std::string db_path) : players_(), currentPhase_(4), round_(INIT_ROUND), roundSubmission_(), QM_(db_path) {}

Player* GameSession::FindPlayerId(int playerId)
{
    for (const auto& p : GetPlayers())
    {
        if (p->GetPlayerId() == playerId)
            return p;
    }
    throw std::runtime_error("Player with ID " + std::to_string(playerId) + " not found ");
}

Submission* GameSession::FindSubmission(int SubmissionId)
{
    for (auto& s : roundSubmission_)
    {
        if (s.GetSubmissionId() == SubmissionId)
        {
            return &s;
        }
    }
    return nullptr;
}

Submission* GameSession::FindPlayerSubmission(int PlayerId)
{
    for (auto& s : roundSubmission_)
    {
        if (s.GetAuthorId() == PlayerId)
        {
            return &s;
        }
    }
    return nullptr;
}

bool GameSession::FindIdSubmission(int PlayerId)
{
    for (auto& s : roundSubmission_)
    {
        if (s.GetAuthorId() == PlayerId)
        {
            return true;
        }
    }
    return false;
}

void GameSession::ProcessPlayerInput(const int playerId, const PlayerAction playerAction)
{
    if (playerAction.Type == ActionType::Connetion)
    {
        std::unique_ptr<Player> p = std::make_unique<Player>(playerId, playerAction.Text);
        AddPlayer(std::move(p));
    }
    else if (playerAction.Type == ActionType::Rename)
    {
        Player* p = FindPlayerId(playerId); 
        p->SetPlayerName(playerAction.Text);
    }
    else if (playerAction.Type == ActionType::SubmitBluff)
    {
        Submission s(nextSubmissionId_,playerAction.Text, playerId);
        nextSubmissionId_++;
        roundSubmission_.push_back(s);
        if (players_.size() == roundSubmission_.size())
        {
            SwitchRoundPhase();
        }
    }
    else if (playerAction.Type == ActionType::UseHelper)
    {
        Player* p = FindPlayerId(playerId); 
        std::cout << "[GameSession::ProcessPlayerInput] Player: " << playerId << " use helper " << (playerAction.Text == "1") << std::endl;
        p->SetPlayerUsedHelper(playerAction.Text == "1");
    }
    else if (playerAction.Type == ActionType::SubmitVote)
    {
        if (playerAction.Text == "0")
        {
            Player* p = FindPlayerId(playerId);
            p->IncrementIncScore(CORRECT_ANSWER_WEIGHT);
        }
        else 
        {
            Submission* sub = FindSubmission(std::stoi(playerAction.Text));
            sub->AddVoterId(playerId);
        }
        countVotes_++;
        std::cout << "[GameSession::ProcessPlayerInput] Votes: " << countVotes_ << " players: " << players_.size() << "\n";
        if (countVotes_ == players_.size())
        {
            SwitchRoundPhase();
            countVotes_ = 0;
        }

    }
    else if (playerAction.Type == ActionType::Disconnect)
    {
        if (FindPlayerId(playerId))
        {
            RemovePlayer(playerId);
        }
        else
        {
            std::cerr << "[GameSession::ProcessPlayerInput] Player not found \n";
        }
    }
}

void GameSession::SwitchRoundPhase()
{
    currentPhase_ = (currentPhase_ + 1) % 3;
    if (currentPhase_ == 0)
    {
        roundSubmission_.clear();
    }
}

std::vector<std::tuple<int, int, int>> GameSession::CalculateScores()
{
    std::vector<std::tuple<int,int,int>> result = {};
    int playerId = -1;
    int scorePlayer = -1;
    int incScore = -1;
    Submission* sub;
    for (const auto& p : GetPlayers())
    {
        playerId = p->GetPlayerId();
        sub = FindPlayerSubmission(playerId);
        if (!sub)
        {
            continue;
        }
        incScore = (p->GetPlayerUsedHelper() ? 0.5 : 1) * sub->GetVoterIds().size() * round_ * DECEIVED_PLAYER_WEIGHT + p->GetPlayerIncScore();
        scorePlayer = p->GetPlayerScore() + incScore;

        p->SetPlayerScore(scorePlayer);
        result.push_back(std::make_tuple(playerId, scorePlayer, incScore));
        p->SetPlayerIncScore(0);
        std::cout << "[GameSession::CalculateScore] player ID: " << playerId << ", score player: " << scorePlayer << ", inc: " << incScore << std::endl;
    }
    return result;
}


void GameSession::RestartGame()
{
    currentPhase_ = 4;
    countQuestion_ = 0;
    round_ = INIT_ROUND;
    for (auto& p : GetPlayers())
    {
        p->SetPlayerScore(0);
    }
}

void GameSession::AddPlayer(std::unique_ptr<Player> player)
{
    players_.push_back(std::move(player));
}

void GameSession::RemovePlayer(int playerId)
{ 
    int place = -1;
    auto players = GetPlayers();
    for (int i = 0; i < players_.size(); i++)
    {
        if (players[i]->GetPlayerId() == playerId)
        {
            players_.erase(players_.begin() + i);
            break;
        }
    }
}

std::vector<Player*> GameSession::GetPlayers() const
{
    std::vector<Player*> result;
    for (const auto& player : players_)
    {
        result.push_back(player.get());
    }
    return result;
}

void GameSession::SetPhase(int phase)
{
    currentPhase_ = phase;
}

int GameSession::GetPhase() const
{
    return currentPhase_;
}

void GameSession::AddSubmission(Submission submission)
{
    roundSubmission_.push_back(submission);
}

void GameSession::SetSubmission(std::vector<Submission> submission)
{
    roundSubmission_ = submission;
}

std::vector<Submission> GameSession::GetSubmissions() const
{
    return roundSubmission_;
}

std::vector<VoteOption> GameSession::GetVoteOption() const
{
    std::vector<VoteOption> result = {};

    result.push_back(VoteOption{0, currentQuestion_.GetAnswer()});

    for (const Submission& sub: GetSubmissions())
    {
        result.push_back(VoteOption{sub.GetSubmissionId(), sub.GetSubmissionText()});
    }
    
    return result;
}

void GameSession::IncRound()
{
    round_++;
}

void GameSession::SetRound(int round)
{
    round_ = round;
}

int GameSession::GetRound() const
{
    return round_;
}

Question GameSession::GetQuestion()
{
    return currentQuestion_;
}

void GameSession::SetQuestion(const Question question)
{
    currentQuestion_ = question;
}