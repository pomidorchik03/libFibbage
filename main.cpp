#include <iostream>
#include <sqlite3.h>
// #include <windows.h>
#include "CONFIG.h"
#include "GameSession.h"
#include "QuestionManager.h"

int main() {
    // SetConsoleCP(CP_UTF8);
    // SetConsoleOutputCP(CP_UTF8);

    // DBManager db("question.db");
    
    // Question q = db.GetRandomQuestion().value();
    // vs help = q.GetHelpers();
    // for (int i = 0; i < help.size(); i++)
    //     std::cout << help[i];
    // q = db.GetQuestion(1).value();
    // help = q.GetHelpers();
    // for (int i = 0; i < help.size(); i++)
    //     std::cout << help[i];

    // db.AddQuestion(1,"1232213231", "234234",{"1","2"});

    // sqlite3_close(db);
    // GameSession G("db.db");
    // PlayerAction pl = {ActionType::Connetion, "poik"};
    // G.ProcessPlayerInput(1, pl);
    // std::unique_ptr<Player> p2 = std::make_unique<Player>(2, "loh");
    // G.AddPlayer(std::move(p2));
    // // Submission s(1,"mom", 1);
    // std::cout << G.GetPlayers().size() << "\n";
    // G.RemovePlayer(2);
    // std::cout << "\n" << G.GetPlayers().size() << "\n";
    
    // s.AddVoterId(2);
    // // std::cout << s.GetVoterIds().size();
    // Submission s2("dad", 2);

    // std::vector<Submission> ss = {s, s2};

    // G.SetSubmission(ss);
    
    // for (auto& ps : G.CalculateScores())
    // {
    //     std::cout << std::get<0>(ps) << " " << std::get<1>(ps) << " "  << std::get<2>(ps) << "\n";
    // }
    // G.RemovePlayer(0);
    // std::cout << G.GetPlayers()[0]->GetPlayerId();

}
