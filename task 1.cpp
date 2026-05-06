#include<iostream>
#include<string>
using namespace std;


class node {
public:
	int songid;
	string name;
	float duration;
	node* next;
	node* prev;
};


class doublyList {
private:
	node* head;
public:
	doublyList()
	{
		head = NULL;
	}

	void addsongEnd(int sid, string n, float d)
	{
		node* newNode = new node;
		newNode->songid = sid;
		newNode->duration = d;
		newNode->name = n;
		if (head == NULL)
		{
			newNode->next = NULL;
			newNode->prev = NULL;
			head = newNode;
		}
		else {
			node* curr = head;
			while (curr->next != NULL)
			{
				curr = curr->next;
			}
			newNode->prev = curr;
			curr->next = newNode;
			newNode->next = NULL;
		}
	}

	void deleteSong(string n)
	{
		node* curr = head;
		if (n==head->name)
		{
			head = head->next;
			curr->next = NULL;
			head->prev = NULL;
			delete curr;
		}
		else {
			while (curr->next != NULL)
			{
				if (curr->name==n)
				{
					curr->prev->next = curr->next;
					curr->next->prev = curr->prev;
					delete curr;
					return;
				}
				curr = curr->next;
			}
		}
	}


	void reversePlaylist()
	{
		node* temp = NULL;
		node* curr = head;

		while (curr != NULL)
		{
			temp = curr->prev;
			curr->prev = curr->next;
			curr->next = temp;
			curr = curr->prev;
		}

		if (temp != NULL)
			head = temp->prev;

		cout << "Playlist reversed\n";
	}
	
	void playNext(string n)
	{
		if (head == NULL)
		{
			cout << "Playlist is empty\n";
			return;
		}

		node* temp = head;

		while (temp != NULL)
		{
			if (temp->name == n)
			{
				if (temp->next != NULL)
				{
					cout << "Now Playing: " << temp->next->name
						<< " (" << temp->next->duration << " mins)\n";
				}
				else
				{
					cout << "This is the last song\n";
				}
				return;
			}
			temp = temp->next;
		}

		cout << "Song not found\n";
	}

	void playPrevious(string n)
	{
		if (head == NULL)
		{
			cout << "Playlist is empty\n";
			return;
		}

		node* temp = head;

		while (temp != NULL)
		{
			if (temp->name == n)
			{
				if (temp->prev != NULL)
				{
					cout << "Now Playing: " << temp->prev->name
						<< " (" << temp->prev->duration << " mins)\n";
				}
				else
				{
					cout << "This is the first song\n";
				}
				return;
			}
			temp = temp->next;
		}

		cout << "Song not found\n";
	}


	void display()
	{
		node* temp = head;
		while (temp != NULL)
		{
			cout << temp->songid << " | " << temp->name << " | " << temp->duration <<" | "<<" -> ";
			temp = temp->next;
		}
		cout << " NULL ";
	}
};




int main()
{

	doublyList l;
	cout << "...........Add song end of the linked list............\n ";
	l.addsongEnd(4007, "Kaliya ne rata", 3.06);
	l.addsongEnd(4008, "hamdard ha", 3.09);
	l.addsongEnd(4009, "samjhawa ki", 2.3);
	
	l.playNext("hamdard ha");
	l.playPrevious("samjhawa ki");
	l.reversePlaylist();
	l.display();




	return 0;
}