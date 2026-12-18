#include <iostream>
#include <fstream>
#include <windows.h>//for colors
using namespace std;

//option : 0 banner
void banner(){
	HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
	SetConsoleTextAttribute(h, 9);
    cout << endl;
    cout << "       ####  #   #  ####   #####  ####  " << endl;
    cout << "      #       # #   #   #  #      #   # " << endl;
    cout << "      #        #    ####   ####   ####  " << endl;
    cout << "      #        #    #   #  #      #  #  " << endl;
    cout << "       ####    #    ####   #####  #   # " << endl;
    cout << endl;
    cout << "    ####  #   #   ###   #   #  #   #  #####" << endl;
    cout << "   #      #   #  #   #  #   #  #  #     #  " << endl;
    cout << "   #      #####  #   #  # # #  ###      #  " << endl;
    cout << "   #      #   #  #   #  ## ##  #  #     #  " << endl;
    cout << "    ####  #   #   ###   #   #  #   #  #####" << endl;
    cout << endl;
    SetConsoleTextAttribute(h, 4); 
    cout << "   --- Port Scanner and Risk Checker SIM ---" << endl;
    cout<< endl;
    SetConsoleTextAttribute(h, 14); 
    cout << "               Ahmad Abdullah        "<<endl;
    SetConsoleTextAttribute(h, 7); 
}

//option1: lsiting the pcs
void listpcs(){
    fstream file;
    file.open ( "pcs.txt" , ios_base::in);
    if (!file.is_open()){
        cout<<"PCs list is not present."<<endl;
        return;}

    int id , portcount , port;
    string name , ip;
    int total = 0; //number of pcs listed
    
	cout<<endl;
	cout<<"==========================================================="<<endl ;
	cout<<"ID\tName\t\t\tIP Address\tOpen Ports"<<endl;
    cout<<"==========================================================="<<endl ;
    
    while (file >> id >> name >>  ip >> portcount){
		for (int i = 0 ; i < portcount ; i++){
			file>> port;}
			
   	cout<< id << "\t" << name << "\t\t" << ip << "\t\t" << portcount << endl;
	total ++; //after each loop pc list and total increases
	}
		
	file.close();
	cout<< "\nTotal PCs : "<< total<<endl;
}

//////////////////////////////////////////////////////////////////////////
//option2: scanning
string servicename(int port){
	if (port == 21   )  return "FTP";
	if (port == 22  )  return "SSH ";
	if (port ==  23 )  return "TELNET ";
	if (port == 80 )  return "HTTP ";
	if (port == 25 )  return "SMTP";
	if (port ==  135 )  return "RPC ";
	if (port ==  139 )  return "NETBIOS ";
	if (port == 443  )  return "HTTPS";
	if (port ==  445 )  return "SMB ";
	if (port ==  3306 )  return "MYSQL ";
	if (port ==   3389)  return "RDP ";
	if (port ==  5900)  return "VNC ";
	if (port == 8080 )  return "HTTP-ALT ";
	return "Uknown";
}

int portscore(int port){
	if(port == 443 || port==25 ) return 0;
	if( port == 8080 || port == 80 ) return 1 ;
	if( port == 22 || port == 135 || port == 139) return 2;
	if(port == 21 || port == 3306 || port == 5900 ) return 3;
	if(port == 23 || port == 445 || port == 3389 ) return 4;
	return 1 ;
}

string portrisk(int score){
	if (score <=2) return "LOW RISK!";
	if ( score <= 7) return "MEDIUM RISK!!";
	if (score <= 14 ) return "HIGH!!!";
	return "CRITICAL!!!!";
}

void scanner(){
	HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
	SetConsoleTextAttribute(h, 13);
	
	cout<<"\n=================SCANNER======================"<<endl;
	int tobescanned;
	cout<<"\nEnter PC ID : ";
	cin>> tobescanned ;
	
	fstream file;
    file.open ( "pcs.txt" , ios_base::in);
    if (!file.is_open()){
        cout<<"PCs list is not present."<<endl;
        return;}

    int id , portcount , port;
    string name , ip;
    bool found = false;//we havent find rthe pc yet 
    
    while(file >> id >> name >> ip >> portcount){ // " >>" works as a bookmark after each >> it read starts from the next one 
    	bool match = ( id == tobescanned );
    	int score = 0;
	    	if (match){
	    		found = true;
	    		cout << "\nScanning "<< name << " at IP: "<< ip << " **** "<<endl;
	    		cout <<endl;
	    		if (portcount== 0 ){
	    			cout <<"No open ports found."<< endl;}
			}
		
			for(int i = 0 ; i < portcount ; i++){
				file>> port;
				if (match){
					cout<<" Port "<< port << " of service "<< servicename(port) << " | score : " << portscore(port);
					if(portscore(port)>=3){
						cout<<" ***Risky*** ";
					}
					cout<< endl;
					score = score + portscore(port);
				}
			}
			
			if(match){
				SetConsoleTextAttribute(h, 4);
				cout<<"\n===================RISK======================="<<endl;
				cout<<endl;
				cout<<"Risk score on " << name << ": "<< score<<endl;
				cout<<"Risk level on " << name << ": " << portrisk(score)<<endl;
				SetConsoleTextAttribute(h, 13);
			}
	}
	file.close();
	if(!found){
		cout<<"\nPC ID was not found. NO scan happend."<<endl;
	}	
}

//////////////////////////////////////////////////////////////////////////////////////
//option 3: port closing

void portcloser(){
	HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
	SetConsoleTextAttribute(h, 11);
	
	cout<<"\n=================PORT CLOSER======================"<<endl;
	int tobeclosed;
	cout<<"\nEnter PC ID : ";
	cin>> tobeclosed ;
	
	int sure = 0 ;
	cout<<"Are you  sure you want to close ALL ports of PC" << tobeclosed <<" ? (1 = yes , 0 = no ) : ";
	cin>>sure;
	if(sure != 1){
		cout<<"Port Closer was canclled.No changes happened."<<endl;
		return;
	}
	//we r gonna load the files into these arrays 
	const int MAXPC = 100;
	const int MAXPORT = 100;
	int id[MAXPC];
	string name[MAXPC];
	string ip[MAXPC];
	int portcount[MAXPC];
	int ports [MAXPC][MAXPORT];
	int total = 0;
	
	fstream file;
	file.open("pcs.txt", ios_base::in );
	if(!file.is_open()){
		cout<<"Ports to be closed  were unable to be loaded."<<endl;
		return;
	}	
	
	while(total< MAXPC && file >> id[total] >> name [total] >> ip[total]  >> portcount[total]){
		for(int i = 0 ; i < portcount[total]; i++){
			file >> ports[total][i];
		}
		total ++;	
	}
	file.close();
	
	
	int pcslot= -1 ;
	for(int i = 0 ; i < total ; i++){
		if(id[i]== tobeclosed){
			pcslot = i;
		}
	}
	
	if(pcslot == -1){
		cout<<"\nPC ID was not found. NO port closing happend."<<endl;
		return;
	}
	int closedport = portcount [pcslot];
	portcount[pcslot] = 0 ;
	
	file.open("pcs.txt" , ios_base::out);
	for(int i = 0 ; i < total ; i++){
		file << id [i] <<" " <<  name[i] <<" "<< ip[i]<<" "<<portcount[i];
			for (int j = 0 ; j < portcount [ i ] ; j++){
				file<<" "<< ports[i][j];
			}
			file<< endl;
	}
	file.close();
	
	cout<< "\nClosing ports of  "<< name[pcslot] << " at IP: "<< ip[pcslot] << " **** "<<endl;
	if(closedport == 0){
		cout<<"PC has no open ports."<<endl;
	}
	else{
		cout<< closedport << " port/ports closed. The database is updated."<<endl;
	}
	
}

int main (){
	banner();
	HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
	

    int choice;
	do{
		SetConsoleTextAttribute(h, 10);
	    cout << endl;
        cout << "===== CYBER CHOWKI  =====" << endl;
        cout << "1. List PCs" << endl;
        cout << "2. Scan a PC by ID" << endl;
        cout << "3. Close all ports of a PC" << endl;
        cout << "4. Exit Program" << endl;
        cout << "Choice: ";
        cin >> choice;
        SetConsoleTextAttribute(h, 7);
        
        if (cin.fail()){                         // the user typed letters, not a number
        	cin.clear();                         // make cin work again
            cin.ignore(1000, '\n');              // throw away what was typed
            choice = 0;
        }
        
        if (choice== 1){
        	listpcs();}
        if (choice== 2){
        	scanner();
			SetConsoleTextAttribute(h, 7);}
        if (choice == 3 ){
        	portcloser();
			SetConsoleTextAttribute(h, 7);}
	}
	while (choice !=4);

	




return 0 ;
}