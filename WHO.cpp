#include <iostream>
#include <string>
using namespace std;

class player {
public:
    bool blue, red, pink;
    bool sword;

    player() {
        blue  = red = pink = false;
        sword = false;
    }

    bool hasallkeys() {
        return blue && red && pink;
    }
};

class gameobj {
public:
    virtual void interact(player &p) = 0;
    virtual ~gameobj() {};
};

class key : public gameobj {
public:
    string color;
    key(string c) : color(c) {}

    void interact(player &p) override {
        cout << "\n----------------------------------------\n";

        // Room-specific story based on key color
        if (color == "BLUE" || color == "blue") {
            cout << "You enter the Secret Room.\n";
            cout << "On the ceiling, you see a rope swinging slowly on its own.\n";
            cout << "Something glints on the dusty floor...\n";
        }
        else if (color == "RED" || color == "red") {
            cout << "You step into the Room of Illusions.\n";
            cout << "The walls breathe in and out, and your reflection smiles without you.\n";
            cout << "A red key appears where your heart should be.\n";
        }
        else if (color == "PINK" || color == "pink") {
            cout << "You reach the Locked Exit Door.\n";
            cout << "Scratches cover the wood, as if someone tried to claw their way out.\n";
            cout << "A faint pink glow surrounds the keyhole… and a pink key lies nearby.\n";
        }
        else {
            cout << "You feel a strange presence in this room.\n";
        }

        cout << "\nYou have picked a " << color << " key.\n";
        cout << "----------------------------------------\n";

        // Update player state
        if (color == "BLUE" || color == "blue")      p.blue = true;
        else if (color == "RED" || color == "red")   p.red  = true;
        else if (color == "PINK" || color == "pink") p.pink = true;
    }
};

class Tehaamonster : public gameobj {
public:
    void interact(player &p) override {
        cout << "\n----------------------------------------\n";
        cout << "THE MONSTER CAUGHT YOU *_*\n";
        cout << "TRY AGAIN...\n";
        cout << "--------------- GAME OVER ---------------\n";
        cout << "----------------------------------------\n";
    }
};

class letter : public gameobj {
public:
    void interact(player &p) override {
        string choice;

        cout << "DO YOU WISH TO READ LETTER (yes/no): ";
        cin >> choice;

        if (choice != "yes") {
            cout << "\n----------------------------------------\n";
            cout << "Your story is incomplete.\n";
            cout << "---------------------------------------------\n";
            return;
        }

        cout << "\n----------------------------------------\n";
        cout << "Hello Tehaam,\n";
        cout << "These are your parents speaking.\n";
        cout << "We hope you make it out of this alive.\n";
        cout << "Under the letter, you feel something cold...\n";
        cout << "You have picked up a rusty SWORD.\n";
        cout << "----------------------------------------\n";

        p.sword = true;
    }
};

class room {
public:
    string name;
    gameobj *obj;
    room *left;
    room *right;

    room(string n) {
        name = n;
        obj = NULL;
        left = right = NULL;
    }
};

class allobjects {
public:
    static gameobj* obj(string type, string color = "") {
        if (type == "key")     return new key(color);
        if (type == "monster") return new Tehaamonster();
        if (type == "letter")  return new letter();
        return NULL;
    }
};

room* monstermove(room *monsterroom) {
    if (monsterroom != NULL && monsterroom->left != NULL)
        return monsterroom->left;
    return monsterroom;
}

//==================


class stack_health{
	public:
		int size;
		int top;
		int* arr;
		
	stack_health(){
		size = 4;
		arr = new int[size];
		top = -1;
	}
	
	

	bool empty(){
		if (top ==-1){
		return true;
			} else {
			return false;
	}
	}
	
	bool full(){
	if(top == size - 1)	{
		return true;
	} else {
		return false;
	}
	}
	
	
	
	void push_health(int health){
		if(full()){
			cout<<"Health is full!"<<endl;
			
		} else {
			top++;
			arr[top] = health;
		}
	}
	
	void pop_health(){
		if(empty()){
			cout<<"You are dead!"<<endl;
		} else{
			top --;
			
		}
	}
	
	void display_health(){
		if(empty()){
			cout<<"You have 0 health."<<endl;
		} else {
		cout<<arr[top]<<endl;
			}
		
	}	
};


class inventory_queue{
	public:
		int front, rear;
		string *arr;
		int size;
		
		
	inventory_queue(){
		 size =2;
		arr = new string[size];
		front = -1;
		rear = -1;
	}

	
	bool full(){
		if (front == size -1){
			return true;
		} else {
			return false;
		}
	}
	
	
	bool empty(){
		if(front == -1 || front>rear){
			return true;
		} else {
			return false;
		}
	}
	
	
	void enqueue(string item){
	if(full()){
		cout<<"Your inventory is full!"<<endl;
	}	else {
		rear++;
		arr[rear] = item;
		
		if(front ==-1){ front++;
		}
	}
	}
	
	
	void dequeue(){
		if(empty()){
			cout<<"Your inventory is empty!"<<endl;
		} else {
			front ++;
		}
	}
	
	
	void display(){
		if(empty()){
			cout<<"Your inventory is currently empty."<<endl;
		} else {
			cout<<"Current Inventory:"<<endl;
			for(int i = front ; i<=rear; i++){
				cout<<arr[i]<<endl;
			}
		}
	}
};


class list_node{
	public:
		string data;
		list_node* next;
		list_node* prev;
		
	list_node(string data){
		this ->data = data;
		next = NULL;
		prev = NULL;
	}	
};



class doubly_linked_list{
	public:
	list_node* head;
	list_node* tail;
	
	doubly_linked_list(){
		head = NULL;
		tail = NULL;
		
	}	
	
	
	void add_at_end(string data){
		list_node* new_node = new list_node(data);
		if(head==NULL){
			head = tail = new_node;
			
		} else {
			tail -> next=new_node;
			new_node->prev = tail;
			tail = new_node;
		}
	}
	
	void remove(string val){
		list_node* curr = head;
while(curr->next->data!=val){
	curr=curr->next;
}		
list_node* temp = curr->next;
list_node* next_to_temp = temp->next;
curr->next = next_to_temp;
next_to_temp->prev = curr;

delete temp;
	}
	
	void display(){
		list_node*curr = head;
		cout<<"----Displaying Map----"<<endl;
		while(curr!=NULL){
			cout<<curr->data<<endl;
			cout<<"--->"<<endl;
			curr = curr->next;
		}
	}
};


class person{
	public:
		stack_health health;
		inventory_queue inventory;
		doubly_linked_list map;
		
	
		
		person(){
	health.push_health(2);
	health.push_health(5);
	health.push_health(7);
	health.push_health(10);
	
	map.add_at_end("Stairway");
	
	inventory.enqueue("Flashlight");
	
	
		}
};



//==========================
class ItemNode
{
    public:
    string name;
    string description;
    string clue;       
    int dangerImpact;     
    bool picked;          
    ItemNode* next;

    ItemNode(string n, string d, string c, int di) 
    {
        name = n;
        description = d;
        clue = c;
        dangerImpact = di;
        picked = false;
        next = NULL;
    }

    void inspect() 
    {
        cout << endl << "You examine the " << name << "..." << endl;
        cout << description << endl;
       
        if (!picked) 
        {
            cout << clue << endl;
            picked = true;
        }
    }
};

class Room 
{
    public:
    string roomName;
    string roomDescription;  
    Room* next;
    Room* prev;
    ItemNode* itemHead;

    Room(string rn, string rd) 
    { 
        roomName = rn;
        roomDescription = rd;
        next = NULL;
        prev = NULL;
        itemHead = NULL;
    }

    void displayItems() 
    { 
        if (itemHead == NULL) 
        {
            cout << "There are no obvious objects here... but the dark has a curiosity." << endl;
            return;
        }

        cout << "You see:" << endl;

        ItemNode* temp = itemHead; 
        int idx = 1;

        while (temp != NULL) 
        {
            cout << "  " << idx << ". " << temp->name;
            if (temp->picked) cout << " (taken)";
            cout << endl;

            temp = temp->next;
            idx++;
        }
    }
};

class InventoryStack 
{
    public:
    string items[20];
    int top;

    InventoryStack() { top = -1; }

    void push(string ItemName) 
    {
        if (top < 19) 
        {
            top++;
            items[top] = ItemName;  
            cout << "(Inventory) Added: " << ItemName << endl;
        } else 
        {
            cout << "(Inventory) cannot add: inventory full" << endl;
        }
    }

    void display() 
    {
        cout << endl << "--- Inventory---" << endl;
        if (top == -1) 
        {
            cout << "  (empty)" << endl; 
            return;
        }
        
        for (int i = top; i >= 0; --i) cout << "  - " << items[i] << endl;
    }

    bool hasItem(string ItemName) 
    {
        for (int i = 0; i <= top; ++i)
            if (items[i] == ItemName) return true;
        return false;
    }
};

void dangerDisplay(int dangerLevel)
{
    cout << "Danger Level: " << dangerLevel << "/100" << endl;
    if(dangerLevel >= 70 && dangerLevel < 100)
        cout << "A pressure builds, you are all confused,the walls feel closer. Your heart races." << endl;
}

// Select item from current room
ItemNode* selectItem(Room* room) 
{
    if (room->itemHead == NULL)
    {
        cout << "Nothing to inspect." << endl;
        return NULL;
    }

    int total = 0;
    ItemNode* temp = room->itemHead;                     
    while (temp != NULL) 
    { 
        total++; 
        temp = temp->next;
    }

    cout << "Which object number (1-" << total << ")? ";
    int pick;
    cin >> pick;
    if (pick < 1 || pick > total) 
    {
        cout << "Invalid choice." << endl;
        return NULL;
    }

    temp = room->itemHead;               
    int idx = 1;
    while(idx < pick)
    { 
        temp = temp->next; 
        idx++; 
    }
    return temp;
}

class Player 
{
    public:
    Room* currentRoom;   
    InventoryStack inventory;
    int dangerLevel;

    Player()
    { 
        currentRoom = NULL; 
        dangerLevel = 0;
    }

    virtual void moveForward() = 0;
    virtual void moveBackward() = 0;
    virtual void inspectItem() = 0;
    virtual void showInventory() = 0;
};

class BasementPlayer : public Player 
{
    public:
    bool hasMirrorFragment; 

    BasementPlayer(Room* currentRoom) 
    {  
        this->currentRoom=currentRoom;
        dangerLevel = 0;
        hasMirrorFragment = false;
    }

    void moveForward() override 
    {
        if (currentRoom->next) 
        {
            currentRoom = currentRoom->next;
            cout << "You move forward." << endl;
            dangerLevel += 15;
        } else cout << "Path blocked." << endl;
        dangerDisplay(dangerLevel);
    }

    void moveBackward() override 
    {
        if (currentRoom->prev)
        {
            currentRoom = currentRoom->prev;
            cout << "You move backward." << endl;
            dangerLevel += 10;
        } else cout << "No way back." << endl;
        dangerDisplay(dangerLevel);
    }

    void inspectItem() override 
    {
        ItemNode* item = selectItem(currentRoom);
        if (item)
        {
            item->inspect();

            if (!inventory.hasItem(item->name))
                inventory.push(item->name);

            dangerLevel += item->dangerImpact;

            if (item->name == "Mirror Fragment")
                hasMirrorFragment = true;
        }

        dangerDisplay(dangerLevel);
    }

    void showInventory() override
    {
        inventory.display();
    }
};

//=========================







int main(){
	

	
	cout<<"WHO AM I?"<<endl;
	cout<<"A psychological horror game concept."<<endl;
	cout<<"--------------------------------------------------------------"<<endl;
	cout<<"You exist. You don't remember your name or where you came from, but you exist.'"<<endl;

	cout<<"You are standing in front of a dark, rusty and old house. The atmosphere is haunting."<<endl;
	cout<<endl;
	cout<<"When you look behind, there are woods that stretch to infinity. The trees touch the skies."<<endl;
	cout<<endl;
	cout<<"With no option but to move forward, you enter the house. The door creaks open, rats scurry away and the moonlight paints the hallways."<<endl;
	cout<<"With shaking hands you let go of the door handle."<<endl;
	cout<<"The door closes behind you with a loud boom."<<endl;
	cout<<"In a matter of seconds, the entrance has turned into a cemented wall."<<endl;
	cout<<""<<endl;
	cout<<"!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!"<<endl;
	cout<<"You are trapped! Fear consumes your nerves."<<endl;
	cout<<"There are only three options in front of you now:"<<endl;
	cout<<"Option 1: Explore the ground floor."<<endl;
	cout<<"Option 2: Explore the basement."<<endl;
	cout<<"Option 3: Explore the attic."<<endl;
	int choice;
	cin>>choice;
	
	if(choice ==1){
		cout<<"Playing Fatima's Module!"<<endl;
		
	
 player p;

    cout << "\n----------- LET'S BEGIN -----------\n\n";

    

    
    room *start    = new room("the First Floor Entrance");
    room *r1       = new room("the Suicide Room");
    room *r2       = new room("the Room of Illusions");
    room *r3       = new room("a Secret Room");
    room *exitroom = new room("a Locked Exit Door");

    // Links
    start->right = r1;
    r1->left     = start;
    r1->right    = r2;
    r2->left     = r1;
    r2->right    = r3;
    r3->left     = r2;
    r3->right    = exitroom;
    exitroom->left = r3;

    // Objects (you can rearrange which room has what)
    r1->obj       = allobjects::obj("letter");      // letter in Suicide Room
    r2->obj       = allobjects::obj("key",  "RED"); // red key
    r3->obj       = allobjects::obj("key",  "BLUE");// blue key
    exitroom->obj = allobjects::obj("key",  "PINK");// pink key at exit

    room *monsterroom = exitroom;  // starts at the end
    room *current     = start;
    string move;

    while (true) {
        cout << "\n----------------------------------------\n";
        cout << "You are in: " << current->name << "\n";
        cout << "----------------------------------------\n";

        // Monster encounter
        if (current == monsterroom) {
            if (p.sword) {
                string action;
                cout << "\n-----------------\n";
                cout << "The monster appears in front of you, it looks familiar but you don't know how.\n";
                cout << "But you have a sword with you.\n";
                cout << "Do you wish to FIGHT it or FLEE like a coward?\n";
                cin >> action;

                if (action == "fight" || action == "FIGHT") {
                    cout << "YOU DRAW YOUR MIGHTY SWORD AND STAB THE MONSTER!\n";
                    cout << "\n------------------------------\n";
                    monsterroom = NULL; // monster dead
                } else {
                    Tehaamonster temp;
                    temp.interact(p);
                    break;
                }
            } else {
                Tehaamonster temp;
                temp.interact(p);
                break;
            }
        }

        // Room object interaction
        if (current->obj != NULL) {
            current->obj->interact(p);
            current->obj = NULL;
        }

        // Escape condition
        if (current == exitroom && p.hasallkeys()) {
            cout << "\n----------- CONGRATULATIONS! YOU ESCAPED -----------\n\n";
            cout << "This entire experience was a figment of your imagination.\n";
            cout << "You were never truly in the woods.\n\n";
            cout << "You were attempting to escape from a mental asylum.\n";
            cout << "The monsters you saw were actually guards.\n";
            cout << "Your mind crafted this nightmare as a defense.\n\n";
            cout << "--------------- THE NEXT GAME IS YOUR LIFE ---------------\n";
            break;
        }

        // Movement
        cout << "\nMove (left/right): ";
        cin >> move;

        if (move == "left" && current->left != NULL) {
            current = current->left;
        }
        else if (move == "right" && current->right != NULL) {
            current = current->right;
        }
        else {
            cout << "\n---------- ERROR: YOU CAN'T GO THAT WAY ----------\n";
        }

        // Monster moves after player (if still alive)
        monsterroom = monstermove(monsterroom);
    }

    return 0;
}


	else if(choice ==2){
		cout<<"Playing Iraj's Module!"<<endl;
		
		 
  
 Room* r1 = new Room("Storage Room", "The air is thick with dust and old sorrow.");    
    Room* r2 = new Room("Washing Corner", "Wet stone glistens beneath weak light. Rusted machines stand in silence, their drums slightly ajar, as if something once climbed inside on its own. The scent of soap lingers, unable to hide what rotted beneath it.");
    Room* r3 = new Room("Furnace Room", "The furnace hums with a quiet anger. Warmth and rot mix into something that remembers faces.");
    Room* r4 = new Room("Preservation Room", "The air here is unnaturally still. Shelves line the walls, packed with sealed jars and wrapped bundles. Nothing has decayed. Nothing has been allowed to move on.");
    Room* r5 = new Room("Root Cellar", "Fresh earth, still warm. A mirror shard lies among the graves like a missing eye.");

    r1->next = r2; r2->prev = r1;
    r2->next = r3; r3->prev = r2;
    r3->next = r4; r4->prev = r3;
    r4->next = r5; r5->prev = r4;

    
    r1->itemHead = new ItemNode("Worn Teddy", "The teddy is battered, its fur matted and darkened with age. Its stitched eyes follow you, unblinking, too aware, too knowing. The fabric smells of iron and something sour, like old blood lingering beneath innocence. Beneath its paw, a folded scrap of paper twitches as if breathing, though no wind stirs it. You feel a presence pressing against the back of your mind.", "The paper quivers faintly, a whisper of something long forgotten. Perhaps it wants you to notice what it guards.", 5);
    r1->itemHead->next = new ItemNode("Child's Drawing", "Crayon family portrait. The mother's face is violently blacked out. Behind the scribble, a faint outline of a small hand.", "You feel a memory trying to unfold; perhaps something torn or hidden below.", 5);
    r1->itemHead->next->next = new ItemNode("Warm Key", "Wrapped in a strip of cloth. It's still warm as if someone held it minutes ago.", "It feels importantâ€¦ but something inside screams you should leave it be.", 15);

    
    r2->itemHead = new ItemNode("Half-Melted Sleeve", "Part of a child sleeve, melted into stiff ripples as if pressed against scalding metal. The faded pattern peeks through. The size the shape it matches the child you saw erased.", "It resonates with the erased child in the drawing.", 5);
    r2->itemHead->next = new ItemNode("Broken Music Box", "The lid twitches when you breathe. Inside, bent metal teeth scrape against each other, forcing out a lullaby that stutters on the same wrong note.", "The sound worms into your thoughts, but the feeling it leaves does not match the child in the drawing.", 15);
    r2->itemHead->next->next = new ItemNode("Handwritten Note", "A scrap of paper water-warped and stuck inside the drain grate. Shaky writing bleeds into the fibers: 'She could not choose both.'", "The words settle heavily after what you saw in the drawing and the cloth.", 5);

    
    r3->itemHead = new ItemNode("Family Locket", "A metal locket. Inside is a portrait: a smiling mother, one child held close, the other standing slightly apart.", "The portrait must indicate unequal love.", 5);
    r3->itemHead->next = new ItemNode("Ash-Stained Confession Page", "A sheet of paper peeled from a half-burnt notebook. The ink is smeared by heat and shaking hands. One line is still readable: 'One of them had to be erased, so the other could remain perfect.'", "These are not the words of grief. These are the words of selection.", 5);
    r3->itemHead->next->next = new ItemNode("Handprint", "A soot-black handprint burned permanently into the furnace wall.", "It feels important because it is violent. But violence alone explains nothing.", 15);

    
    r4->itemHead = new ItemNode("Preserved Doll Head", "Floating eyes caught mid-blink. When you breathe it blinks with you.", "Holding it might reveal what she tried to keep forever.", 5);
    r4->itemHead->next = new ItemNode("Polished Silver Tray", "A serving tray scrubbed so obsessively that your warped face floats inside it. The reflection bends strangely, like it prefers another shape.", "Combine this with what you've seen before; a hidden story may appear.", 5);
    r4->itemHead->next->next = new ItemNode("Glass Jar of Ash", "A dusty jar filled with dark ash.", "It seems important but is not.", 15);

   
    r5->itemHead = new ItemNode("Burial Sheet", "A heavy cloth, darkened with the imprint of what it once covered. It quivers slightly, as if breathing. A whisper seems trapped within its folds: 'Only what is seen can leave.'", "This sheet does not just hide; it demands attention. Look closely, or the path will remain invisible.", 5);
    r5->itemHead->next = new ItemNode("Mirror Fragment", "A jagged shard of mirror that devours the dim light, fracturing it into shadows that twitch and stare. When you look, your reflection shivers, lips parting as if speaking: 'You were the one she chose. Only through me can you leave.'", "This shard is not just glass. It is the truth, the judgment, the passage. To hold it is to confront the house itself.", 5);
    r5->itemHead->next->next = new ItemNode("Rusted Lantern", "A lantern caked in rust and soot. It feels like it should illuminate something important, but the glass is cracked and no flame will hold.", "It tempts you to try, but it cannot guide you. Its light deceives.", 15);

    BasementPlayer basementplayer(r1);

    cout << "You descend into the basement of a house where love once existed, but only in fragments. The air hangs thick with guilt and unspoken acts. Every object seems placed with purpose. Every shadow watches. The stairs close softly behind you. The house does not welcome you. It waits." << endl;

    
    while (true) {
        cout << endl << endl <<  basementplayer.currentRoom->roomName << " " << endl;
        cout <<  basementplayer.currentRoom->roomDescription << endl;
        

         basementplayer.currentRoom->displayItems(); 

        if ( basementplayer.hasMirrorFragment) {
            cout << endl << "A slow creak. A gap opens in the far wall; light slips in." << endl;
            cout << "You step through it. YOU WIN" << endl;
            break;
        }

        cout << endl << "What do you do?" << endl
             << "1. Move forward  2. Move backward  3. Inspect object  4. Show inventory  5. Quit" << endl
             << "Choice: ";
        int choice;
        if (!(cin >> choice)) 
        { 
            cin.clear(); 
            cin.ignore(100); 
            continue; 
        }

        switch (choice) 
        {
            case 1: basementplayer.moveForward(); break;
            case 2:  basementplayer.moveBackward(); break;
            case 3: basementplayer.inspectItem(); break;
            case 4:  basementplayer.showInventory(); break;
            case 5: cout << "You give up." << endl; return 0;
            default: cout << "Unknown action." << endl; break;
        }

        if ( basementplayer.dangerLevel >= 100)
        {
            cout << endl << "You are trapped in the basement forever... GAME OVER" << endl;
            break;
        }
    }

    return 0;
}



	 else if(choice == 3){
		cout<<"Playing Sajal's Module!"<<endl;
		
			person p1;
	cout<<endl;
	cout<<"You have entered the attic."<<endl;
	cout<<endl;
	cout<<"How convenient. You already have a flashlight!"<<endl;
	p1.inventory.display();
	cout<<"~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~"<<endl;
	cout<<"Your foot bumps into something that feels like a tree log. It is hard and unmoving."<<endl;
		cout<<endl;
	cout<<"The dark makes it hard to see. You try making out what it is -- only to realise the worst."<<endl;
		cout<<endl;
	string d;
	cout<<"Do you shine your flash light on the object?"<<endl;
	cin>>d;
	if(d=="yes" || d=="Yes"){
	
		cout<<"It is a dead body that looks just like you! You scream in terror!"<<endl;
		cout<<"!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!"<<endl;
		cout<<"All of a sudden, the corpse begins moving."<<endl;
		cout<<"You woke it up!"<<endl;
		cout<<endl;
		
		
		int fight;
		cout<<"Press 1 to RUN AWAY and press 2 to ENGAGE"<<endl;
		cin>>fight;
		if(fight==1){
			cout<<"You run for your life."<<endl;
				cout<<endl;
			cout<<"You end up in a room with broken mirrors all around."<<endl;
			
			p1.map.add_at_end("Room with broken mirrors");
			p1.map.display();
				cout<<endl;
				int a;
				cout<<"Press any number to shut the door."<<endl;
				cin>>a;
			cout<<"You shut the door and lock it!"<<endl;
			cout<<""<<endl;
			int b;
			cout<<"Press any number to continue."<<endl;
			cin>>b;
			cout<<"You feel the walls closing in!"<<endl;
			cout<<endl;
			int c;
			cout<<"Press any number to continue."<<endl;
			cin>>c;
			cout<<endl;
				cout<<"----------------------------------------------------------------------"<<endl;
			cout<<"You find a knife."<<endl;
		    cout<<endl;
		    	p1.inventory.enqueue("knife");
		    	p1.inventory.display();
		    cout<<endl;
				cout<<"----------------------------------------------------------------------"<<endl;
				
		    	cout<<"!!!!!!!!!!!!!!!!!!!!!!!!"<<endl;
		    	cout<<"All of a sudden, you encounter an odd-looking creature."<<endl;
		    	cout<<"Its limbs are long and boney. It slowly begins approaching you."<<endl;
		    	cout<<"Fear consumes your nerves."<<endl;
		    	cout<<"!!!!!!!!!!!!!!!!!!!!!!!!"<<endl;
		    	cout<<endl;
		    	cout<<"Do you engage?"<<endl;
		    	cout<<"PRESS 1 TO USE YOUR KNIFE - PRESS 2 TO USE YOUR HANDS."<<endl;
		    	int d;
		    	cin>>d;
		    	
		    	if(d==1){
		    		cout<<"You stick your knife into the creature's throat!"<<endl;
		    		cout<<endl;
		    		cout<<"Blood spills all over your new cardigan."<<endl;
		    		cout<<endl;
		    		int e;
		    		cout<<"Press any number to continue"<<endl;
		    		cin>>e;
		    		cout<<endl;
		    		cout<<"You are standing bloodied in the room without windows."<<endl;
		    			int f;
		    		cout<<"Press any number to continue"<<endl;
		    		cin>>f;
		    		cout<<endl;
		    		cout<<"Do you wish to end it all?"<<endl;
		    		cout<<endl;
		    		cout<<endl;
					cout<<endl;
					cout<<endl;
					for(int i =0; i<10; i++){
						cout<<"You dont exist."<<endl;
					}
						int l;
		    		
		    		cout<<"Press any number to continue"<<endl;
		    		cin>>l;
		    		cout<<endl;
		    		cout<<"Do you wish to end it all?"<<endl;
		    		cout<<endl;
		    		int g;
		    		cout<<"Press 1 to die and 2 to live."<<endl;
		    		cin>>g;
		    		if(g==1){
		    			
		    			 cout<<"~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~"<<endl;
			    cout<<"Pixels fly all around you and you come to a realisation. The voice was right."<<endl;
			    cout<<"~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~"<<endl;
			    cout<<"You are just a figment of someone's imagination. You don't exist. And you never will."<<endl;
			    cout<<"~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~"<<endl;
			    cout<<"You close your eyes and wait for the terminal to close and for sir Tehaam to give us a good grade."<<endl;
			    cout<<"~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~"<<endl;
			    	int i;
		    		cout<<"Press any number to end game."<<endl;
		    		cin>>i;
			    cout<<"GAME HAS BEEN EXECUTED."<<endl;
			    cout<<"YOU GOT ENDING: NO, I AM NOT A HUMAN!"<<endl;
			    cout<<"********************************************************"<<endl;
			return 0;
			
					} else {
							cout<<"You look around you and the walls suddenly disappear."<<endl;
							int g;
		    		
		    		cout<<"Press any number to continue"<<endl;
		    		cin>>g;
		    		cout<<endl;
		    		cout<<"The sky is blue. You are in your childhood home."<<endl;
		    			int h;
		    		
		    		cout<<"Press any number to continue"<<endl;
		    		cin>>h;
		    		cout<<endl;
		    		cout<<"The feeling of dread is gone. You are free."<<endl;
		    		cout<<endl;
		    		cout<<endl;
		    		cout<<endl;
							
			cout<<"----------------------------------------------------------------------"<<endl;
			   cout<<"GAME HAS BEEN EXECUTED."<<endl;
			    cout<<"YOU GOT ENDING: I AM A HUMAN!"<<endl;
			    cout<<"********************************************************"<<endl;
			return 0;
				
					} 
					
				} else if (d==2){
					cout<<"You form a fist and swing at the demon."<<endl;
						int j;
		    		cout<<"Press any number to continue."<<endl;
		    		cin>>j;
		    		cout<<endl;
		    		cout<<"The demon eats your hand."<<endl;
		    		cout<<"!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!"<<endl;
		    		cout<<"You yell in agony. You wait for the pain to end."<<endl;
		    			int k;
		    		cout<<"Press any number to continue."<<endl;
		    		cin>>k;
		    		cout<<endl;
		    		cout<<"The demons breaks your bones one by one and eats you like sushi. He uses your blood as dipping sauce."<<endl;
		    		cout<<endl;
		    				
			cout<<"----------------------------------------------------------------------"<<endl;
			   cout<<"GAME HAS BEEN EXECUTED."<<endl;
			    cout<<"YOU GOT ENDING: WINNER WINNER CHICKEN DINNER!"<<endl;
			    cout<<"********************************************************"<<endl;
			return 0;
				
		    	
		    	
			 
		} else {
		
			cout<<"You didn't choose 1 or 2! :("<<endl;
				return 0;
			}
		
		
		
	                 	
					 
			
			
		} else if(fight == 2){
			cout<<"The corpse stabs you!"<<endl;
			p1.health.pop_health();
				cout<<"----------------------------------------------------------------------"<<endl;
			cout<<"CURRENT HEALTH: "<<endl;
			p1.health.display_health();
				cout<<"----------------------------------------------------------------------"<<endl;
			cout<<endl;
			int kill;
			cout<<"Press any number to use your flashlight!"<<endl;
			cin>>kill;
				cout<<"----------------------------------------------------------------------"<<endl;
			cout<<"With a a knife stuck in your abdomen, you manage to kill the corpse-zombie with your flashlight."<<endl;
				cout<<"----------------------------------------------------------------------"<<endl;
			cout<<endl;
			p1.inventory.dequeue();
			p1.inventory.display();
			cout<<endl;
			int wow;
			cout<<"Press any number to continue."<<endl;
			cin>>wow;
				cout<<"----------------------------------------------------------------------"<<endl;
			cout<<"The corpse falls to its demise and vanishes in thin air."<<endl;
			cout<<"You stare at the ashes and hope for an end to this."<<endl;
				cout<<endl;
			cout<<"----After a while of sulking, you hear something.---"<<endl;
			cout<<"'Hello.'"<<endl;
			cout<<"~~~The voice is distorted and robot like."<<endl;
			string reply;
			cout<<"OPTION: REPLY? (yes/no)"<<endl;
			cin>>reply;
			if(reply=="yes" || reply =="YES"){
				cout<<"You said: Hello?"<<endl;}
				else{
					cout<<"The voice is piercing your ears, making them bleed. You can't take it anymore. You reply in agony."<<endl;
				}
					cout<<endl;
				cout<<"'Hello.'"<<endl;
				cout<<"You said: HELLLLOOOOOOO?"<<endl;
					cout<<endl;
				cout<<"'You are not actually playing a game, are you?'"<<endl;
				cout<<"You are apalled that the robot voice thinks your life is a game."<<endl;
					cout<<endl;
				cout<<"You stay silent."<<endl;
					cout<<endl;
				cout<<"PRESS ANY NUMBER TO CONTINUE"<<endl;
				int cont;
					cin>>cont;
				cout<<endl;
				cout<<"'You don't exist.'"<<endl;
				cout<<"The fresh blood coming out of your gut says otherwise. But you remain silent."<<endl;
					cout<<endl;
					cout<<"PRESS ANY NUMBER TO CONTINUE"<<endl;
				int cont1;
					cin>>cont1;
			
				cout<<"You try to reply, but you cant."<<endl;
				cout<<"!!!!!!!!!!!!!!!!!!!!!!!!!!!"<<endl;
				string tryy;
				cout<<"Try harder?"<<endl;
				cin>>tryy;
					cout<<"----------------------------------------------------------------------"<<endl;
				if(tryy=="yes"){
				cout<<"You try harder to speak, only to feel excruciating pain."<<endl; }
				else {cout<<"It doesn't matter whether you try or not. You are destined to lose."<<endl; }
					cout<<"----------------------------------------------------------------------"<<endl;
				p1.health.pop_health();
				cout<<"YOU LOST HEALTH! CURRENT HEALTH: "<<endl;
				p1.health.display_health();
					cout<<"----------------------------------------------------------------------"<<endl;
				string tryyy;
			    cout<<"Try screaming?"<<endl;
			    cin>>tryyy;
			    if(tryyy=="yes"){
			    cout<<"You try to scream, but your throat has been seized. The pain is unbearable."<<endl; }
			    else {
			    	cout<<"Even if you do scream, nobody will hear you."<<endl;
				}
			    	p1.health.pop_health();
			    	cout<<endl;
			    		cout<<"----------------------------------------------------------------------"<<endl;
				cout<<"YOU LOST HEALTH! CURRENT HEALTH: "<<endl;
				p1.health.display_health();
					cout<<"----------------------------------------------------------------------"<<endl;
			    cout<<endl;
			    cout<<"~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~"<<endl;
			    cout<<"Pixels fly all around you and you come to a realisation. The voice was right."<<endl;
			    cout<<"~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~"<<endl;
			    cout<<"You are just a figment of someone's imagination. You don't exist. And you never will."<<endl;
			    cout<<"~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~"<<endl;
			    cout<<"You close your eyes and wait for the terminal to close and for sir Tehaam to give us a good grade."<<endl;
			    cout<<"~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~"<<endl;
			    cout<<"GAME HAS BEEN EXECUTED."<<endl;
			    cout<<"YOU GOT ENDING: NO, I AM NOT A HUMAN!"<<endl;
			    cout<<"********************************************************"<<endl;
			return 0;
			
	
			//ending 2	
			} else {
				
					cout<<"The house consumes you and you stay trapped in it forever."<<endl;
			cout<<"----------------------------------------------------------------------"<<endl;
			   cout<<"GAME HAS BEEN EXECUTED."<<endl;
			    cout<<"YOU GOT ENDING: UNHUMAN!"<<endl;
			    cout<<"********************************************************"<<endl;
			return 0;
				
			}
			
			
			
	
			
	
	
		
		//main option in the beginning for ending 
		
	} else {
		cout<<"You step over the body and continue into the darkness, your flashlight leading the way."<<endl;
		cout<<"----------------------------------------------------------------------"<<endl;
		cout<<"CURRENT LOCATION:"<<endl;
		p1.map.display();
			cout<<"----------------------------------------------------------------------"<<endl;
			cout<<"You venture further, shakily shining your flashlight in the hallway."<<endl;
			cout<<"You find yourself in a room with windows."<<endl;
			p1.map.add_at_end("Room with windows");
			p1.map.display();
				cout<<"----------------------------------------------------------------------"<<endl;
				cout<<"Outside, the sky is blood red."<<endl;
			
					cout<<"----------------------------------------------------------------------"<<endl;
					string yes;
					cout<<"Do you wish to escape from the window?"<<endl;
		        	cin>>yes;
			
		if(yes == "yes"){
			cout<<"You managed to successfully escape from the window."<<endl;
			cout<<"----------------------------------------------------------------------"<<endl;
			   cout<<"GAME HAS BEEN EXECUTED."<<endl;
			    cout<<"YOU GOT ENDING: A NEW BEGINNING WITHOUT KNOWING WHO I AM!"<<endl;
			    cout<<"********************************************************"<<endl;
			return 0;
		} else{
			cout<<"The house consumes you and you stay trapped in it forever."<<endl;
			cout<<"----------------------------------------------------------------------"<<endl;
			   cout<<"GAME HAS BEEN EXECUTED."<<endl;
			    cout<<"YOU GOT ENDING: UNHUMAN!"<<endl;
			    cout<<"********************************************************"<<endl;
			return 0;
		}
	}
	} else {
		cout<<"Invalid Choice! Enter a number between 1 and 3."<<endl;
		cout<<"Restart the Game!"<<endl;
	}
	
}


