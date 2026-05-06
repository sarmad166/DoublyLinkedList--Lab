#include<iostream>
using namespace std;

class Player {
public:
    int PlayerID;
    int Score;
    Player* next;

    Player(int id, int s) {
        PlayerID = id;
        Score = s;
        next = NULL;
    }
};

class Game {
private:
    Player* head;
    Player* current;

public:
    Game() {
        head = NULL;
        current = NULL;
    }

    void addPlayer(int id, int score) {
        Player* newPlayer = new Player(id, score);

        if (head == NULL) {
            head = newPlayer;
            newPlayer->next = head;
            current = head;
            return;
        }

        Player* temp = head;
        while (temp->next != head) {
            temp = temp->next;
        }

        temp->next = newPlayer;
        newPlayer->next = head;
    }

    void removePlayer(int id) {
        if (head == NULL) {
            cout << "No players in game\n";
            return;
        }

        Player* curr = head;
        Player* prev = NULL;

        if (head->next == head && head->PlayerID == id) {
            delete head;
            head = current = NULL;
            cout << "Game Over\n";
            return;
        }

        if (head->PlayerID == id) {
            Player* last = head;

            while (last->next != head)
                last = last->next;

            head = head->next;
            last->next = head;

            if (current == curr)
                current = head;

            delete curr;
            return;
        }

        do {
            prev = curr;
            curr = curr->next;

            if (curr->PlayerID == id) {
                prev->next = curr->next;

                if (current == curr)
                    current = curr->next;

                delete curr;
                return;
            }

        } while (curr != head);

        cout << "Player not found\n";
    }

    void nextTurn() {
        if (current == NULL) {
            cout << "No players\n";
            return;
        }

        current = current->next;
        cout << "Player " << current->PlayerID << "'s turn\n";
    }

    void skipPlayer() {
        if (current == NULL) {
            cout << "No players\n";
            return;
        }

        cout << "Skipping Player " << current->next->PlayerID << endl;
        current = current->next->next;
        cout << "Now Player " << current->PlayerID << "'s turn\n";
    }

    void checkWinner() {
        if (head != NULL && head->next == head) {
            cout << "Winner is Player " << head->PlayerID << endl;
        }
    }

    void display() {
        if (head == NULL) {
            cout << "No players\n";
            return;
        }

        Player* temp = head;

        cout << "\nPlayers in Game:\n";
        do {
            cout << "Player " << temp->PlayerID
                << " | Score: " << temp->Score << endl;
            temp = temp->next;
        } while (temp != head);
    }
};


int main() {
    Game g;

   
    g.addPlayer(1, 10);
    g.addPlayer(2, 20);
    g.addPlayer(3, 15);

    g.display();

    g.nextTurn();
    g.nextTurn();

    g.skipPlayer();

  
    g.removePlayer(2);

    g.display();

    g.checkWinner();

    return 0;
}