#include<stdio.h> //library untuk input output standar seperti printf dan scanf
#include<string.h> //library untuk manipulasi string seperti strlen dan strcpy
#include<stdlib.h> //library untuk malloc dan atoi

struct Node{ //struct digunakan karena satu node memiliki beberapa atribut berbeda dalam satu kesatuan data
    char data;
    char ket[2800];
    struct Node* child[26]; //array pointer ke anak untuk huruf a sampai z akses cepat namun terbatas huruf kecil
    int isLeaf; //penanda apakah node adalah akhir kata digunakan untuk membedakan antara prefix dan kata valid
};

struct Node* createNode(char data){ //fungsi untuk membuat node baru agar bisa digunakan dalam trie
    struct Node* newNode=(struct Node*)malloc(sizeof(struct Node)); //mengalokasikan memori untuk sebuah node
    for(int i=0;i<26;i++){ //loop untuk menginisialisasi semua child agar tidak menunjuk ke alamat acak
        newNode->child[i]=NULL;  //set semua child ke null untuk menandakan belum ada cabang pada node tersebut
    }
    newNode->data=data; //menyimpan karakter pada node agar dapat merepresentasikan huruf dalam kata
    newNode->ket[0]='\0'; //mengosongkan string deskripsi agar tidak berisi karakter sampah dari memori sebelumnya
    newNode->isLeaf=0; //default node bukan akhir kata karena baru dibuat dan belum tentu menjadi akhir kata
    return newNode; //mengembalikan node yang sudah siap digunakan
}

struct Node* insert(struct Node* root,char* data,char* ket){ //fungsi untuk memasukkan kata dan deskripsinya ke dalam trie
    struct Node* temp=root; //pointer sementara digunakan agar root asli tidak berubah selama proses traversal
    for(int i=0;data[i]!='\0';i++){ //looping untuk mengecek setiap huruf dari slang word yang dimasukkan user
        int idx=data[i]-'a'; //mengubah karakter menjadi index 0-25 agar bisa langsung mengakses array child secara cepat dengan indeks tetap
		//program ini hanya terbatas pada kata dengan huruf kecil saja
		//jika bukan a-z, index dapat keluar batas dan program bisa error
	  
	    if(temp->child[idx]==NULL){ //jika di posisi huruf ini belum ada node, artinya huruf tersebut belum pernah dipakai di trie.
            temp->child[idx]=createNode(data[i]); //buat node baru agar jalur kata bisa terbentuk
        }
        temp=temp->child[idx];  //pindah ke node berikutnya sesuai huruf. Jadi kalau huruf pertama sudah ada, lanjut ke huruf kedua, dan seterusnya
    }
    if(temp->isLeaf){ //kalau node terakhir sudah ditandai sebagai leaf, artinya kata ini sudah pernah dimasukkan sebelumnya
        printf("Successfully updated a slang word.\n");
        //maka program menganggap user sedang memperbarui deskripsi kata yang sudah ada
    } else { //kalau node terakhir belum ditandai sebagai leaf, artinya kata ini benar-benar baru
        printf("Successfully released new slang word.\n");
        //maka program menganggap user menambahkan slang word baru ke kamus
    }
    temp->isLeaf=1; //menandai node sebagai akhir kata agar dikenali sebagai kata valid saat pencarian
    strcpy(temp->ket,ket); //menyalin deskripsi ke node namun tidak ada pengecekan panjang sehingga berpotensi overflow jika input terlalu besar
   
    return root; //mengembalikan root karena struktur utama tetap digunakan sebagai akses awal trie
}

struct Node* search(struct Node* root,char* data){ //fungsi untuk mencari kata dalam trie berdasarkan input user
    struct Node* temp=root; //pointer traversal dimulai dari root agar pencarian dilakukan dari awal struktur
    for(int i=0;data[i]!='\0';i++){ //looping untuk mengubah setiap karakter pada kata menjadi angka idx
        int idx=data[i]-'a'; //mengubah huruf menjadi index 0-25 (a=0, b=1, dst)
        if(temp->child[idx]==NULL){ //kalau di posisi huruf ini tidak ada node, artinya kata yang diminta belum pernah dimasukkan
            return NULL; //program langsung mengembalikan NULL sebagai tanda kata tidak ditemukan
        }
        temp=temp->child[idx]; //kalau node ada, lanjutkan ke huruf berikutnya
    }
    //setelah semua huruf dicek, kalau node terakhir memang ditandai sebagai akhir kata (isLeaf==1)
    //maka kata lengkap ditemukan di trie
    if(temp!=NULL&&temp->isLeaf==1){
        return temp;  //kata ditemukan, return node yang menyimpan deskripsi
    }
    //jika tidak ditandai sebagai akhir kata, berarti yang ada hanya awalan/prefix, bukan kata lengkap
    return NULL; //maka dianggap kata tidak ada di kamus
}

int count=1; //variabel global untuk penomoran pada list dan dimulai dari urutan 1
//global ini memudahkan penomoran karena dapat diakses pada berbagai function dan main

void printAll(struct Node* curr,char* buffer,int lenn){ //fungsi ini dipakai untuk menampilkan semua kata yang tersimpan di trie mulai dari node tertentu
	if(curr->isLeaf==1){ 
    //kalau node ini ditandai sebagai leaf, artinya sampai di sini terbentuk sebuah kata lengkap
        buffer[lenn]='\0'; //menutup string dengan null terminator supaya isi buffer jadi string valid
        printf("%d. %s\n",count++,buffer); 
  		//menampilkan kata yang sudah terbentuk di buffer, lengkap dengan nomor urut
        //nomor urut diambil dari variabel global counter yang terus bertambah setiap kali ada kata baru dicetak
    }
    for(int i=0;i<26;i++){ //looping dari 0 sampai 25 untuk mengecek semua kemungkinan huruf a-z
        if(curr->child[i]!=NULL){ //kalau ada anak node di posisi huruf tertentu, berarti ada kata yang lewat node ini
            buffer[lenn]=i+'a'; //menambahkan huruf itu ke buffer di posisi sekarang, sehingga buffer menyusun kata huruf demi huruf
           
		    printAll(curr->child[i],buffer,lenn+1);
            //panggil fungsi ini lagi secara rekursif untuk melanjutkan ke node berikutnya
            //length+1 karena kita menambahkan satu huruf baru ke buffer
            //dengan cara ini, program akan menelusuri semua cabang trie sampai menemukan kata-kata lengkap
        }
    }
}

void printPref(struct Node* root,char* huruf){ //fungsi ini dipakai untuk menampilkan semua slang word yang punya awalan (prefix) sesuai input user
    struct Node* curr=root; //mulai dari root (titik awal trie)
    for(int i=0;huruf[i]!='\0';i++){ //looping untuk mengecek setiap huruf dari prefix yang diminta
        int idx=huruf[i]-'a'; //ubah huruf menjadi index 0-25 (a=0, b=1, dst)
        if(curr->child[idx]==NULL){ //kalau di posisi huruf ini tidak ada node, artinya prefix yang diminta belum pernah dimasukkan
            printf("\nThere is no prefix \"%s\" in the dictionary.",huruf); //program langsung menampilkan pesan bahwa prefix tersebut tidak ada
            return; //hentikan fungsi karena tidak mungkin ada hasil
        }
        curr=curr->child[idx]; //kalau node ada, lanjutkan ke huruf berikutnya untuk memastikan prefix lengkap tersedia
    }
	//kalau semua huruf prefix ditemukan, berarti ada kata-kata yang dimulai dengan prefix itu
    printf("\nWords starts with \"%s\":\n",huruf); //tampilkan header hasil
    char buffer[1200]; //buffer untuk menyusun kata lengkap dari prefix
    strcpy(buffer,huruf); //salin prefix ke buffer sebagai awal kata
    count=1; //reset nomor urut supaya daftar kata dimulai dari 1
  
    printAll(curr,buffer,strlen(huruf));
    //panggil fungsi printAll untuk menelusuri semua cabang trie dari node prefix ini
    //dengan cara ini, semua kata yang punya awalan sesuai input user akan dicetak satu per satu
}

void viewAll(struct Node* curr,char* buffer,int lenn,int* printed){ //fungsi ini dipakai untuk menampilkan semua slang word yang ada di trie tanpa batasan prefix
    //jadi kalau user pilih menu "View All", program akan menelusuri seluruh isi trie dan mencetak semua kata yang tersimpan
    
	if(curr->isLeaf){ //kalau node ini ditandai sebagai leaf, artinya sampai di sini terbentuk sebuah kata lengkap
        buffer[lenn]='\0'; //menutup string dengan null terminator supaya isi buffer jadi string valid
        if(*printed==0){ //kalau ini kata pertama yang ditemukan, tampilkan header dulu
            printf("\nList of all slang words in the dictionary:\n"); //header ini hanya muncul sekali di awal daftar, supaya user tahu ini daftar semua kata
        }
        
		printf("%d. %s\n",++(*printed),buffer);
		//cetak kata yang sudah terbentuk di buffer dan nomor urutnya
        //nomor urut diambil dari variabel printed yang dikirim sebagai pointer, agar nilainya bisa berubah di luar fungsi
    }
    for(int i=0;i<26;i++){ //looping dari 0 sampai 25 untuk mengecek semua kemungkinan huruf a-z
        if(curr->child[i]!=NULL){ //kalau ada anak node di posisi huruf tertentu, berarti ada kata yang lewat node ini
            buffer[lenn]=i+'a'; //menambahkan huruf itu ke buffer di posisi sekarang, sehingga buffer menyusun kata huruf demi huruf
           
		    viewAll(curr->child[i],buffer,lenn+1,printed); //panggil fungsi ini lagi secara rekursif untuk melanjutkan ke node berikutnya
            //length+1 karena kita menambahkan satu huruf baru ke buffer
            //dengan cara ini, program akan menelusuri semua cabang trie dan mencetak semua slang word yang tersimpan
        }
    }
}

int main(){
    struct Node* root=createNode('\0'); //pertama kali program jalan, kita bikin root trie kosong
    //'\0' menunjukkan belum ada huruf yang disimpan (masih kosong)

    while(1){ //program masuk ke infinite loop, agar menu terus ditampilkan sampai user memilih "exit"
        //sehingga user dapat berulang kali menambah, mencari, atau melihat slang word tanpa harus restart program
        
        //menampilkan daftar menu ke layar
        printf("1. Release a new slang word\n");
        printf("2. Search a slang word\n");
        printf("3. View all slang words starting with a certain prefix word\n");
        printf("4. View all slang words\n");
        printf("5. Exit\n");
        printf("Choose menu: ");

        char input[20]; //wadah string untuk menyimpan pilihan menu user sebelum divalidasi dan dikonversi ke angka
        scanf("%s", input); getchar(); //input dibaca sebagai string, bukan langsung integer
        //agar dapat divalidasi terlebih dahulu apakah benar benar angka, bukan huruf atau karakter lain
        //getchar() untuk membersihkan newline dari buffer input

        int valid = 1; //penanda awal kita anggap valid, setelah itu dicek apakah input benar benar angka
        for(int i=0; input[i] != '\0'; i++){ //looping setiap karakter dalam string input
            if(input[i] < '0' || input[i] > '9'){ //jika ada karakter yang bukan angka (ASCII di luar '0'–'9')
                valid = 0; //maka tandai input tidak valid
                break; //hentikan pengecekan, cukup tahu ada satu karakter salah
            }
        } //bagian ini memastikan input menu hanya berisi angka
		//kalau user mengetik huruf atau simbol (contoh "abc" atau "1a"), langsung dianggap tidak valid
        

        if(!valid){  //jika input tidak valid, program kasih pesan error dan balik lagi ke menu tanpa crash
            printf("Invalid input, please enter a number (1-5).\n\n");
            continue;
        }

        int menuChoice = atoi(input); //jika input valid, string angka diubah menjadi integer dengan atoi
        if(menuChoice < 1 || menuChoice > 5){  //mengecek apakah pilihan menu di luar rentang yang tersedia (1–5)
            printf("Menu not available, please choose 1-5.\n\n"); //menampilkan pesan error jika input tidak sesuai
            continue; //mengulang ke awal loop untuk meminta input ulang dari user
        }

        if(menuChoice==1){ //jika user memilih menu 1
            char kata[1200],ket[2800]; //deklarasi array untuk menyimpan slang word (kata) dan deskripsinya (ket)
            int valid=0; //penanda apakah input kata valid atau tidak
            while(1){ //infinite loop sampai input kata valid
                printf("Input a new slang word [Must be more than 1 characters and contains no space]: ");
                scanf("%[^\n]",kata); //membaca input satu baris input (termasuk spasi), sampai newline
                getchar(); //mengambil newline ('\n') dari buffer agar tidak mengganggu input berikutnya
                int len=strlen(kata); //hitung panjang "kata"
                valid=1; //kita asumsikan valid, nanti baru kita cek
                if(len<=1){ //jika panjang <= 1, maka tidak valid
                    valid=0;
                }
                for(int i=0;i<len;i++){
                    if(kata[i]==' '){ //jika ada spasi, tidak valid
                        valid=0;
                        break; //langsung berhenti karena sudah pasti tidak valid
                    }
                }
                if(valid) break; //jika sudah valid, keluar dari loop
            }

            int validz=0; //penanda apakah deskripsi valid atau tidak
            while(1){ //loop sampai deskripsi memenuhi syarat
                printf("Input a new slang word description [Must be more than 1 word]: ");
                scanf("%[^\n]",ket); //membaca satu baris input (termasuk spasi), sampai newline
                getchar(); //mengambil newline ('\n') dari buffer agar tidak mengganggu input berikutnya
                int len=strlen(ket); //hitung panjang "ket" (description)
                int kataCount=0; //variabel untuk menghitung total jumlah kata yang ditemukan
                int inWord=0; //penanda posisi: 0 saat di spasi, 1 saat sedang berada di dalam kata
                for(int i=0;i<len;i++){ //looping sebanyak pajang dari ket (description)
                    if(ket[i]!=' ' && inWord==0){ //jika karakter sekarang bukan spasi dan sebelumnya kita belum berada di dalam kata (inWord==0)
                    //maka ini adalah awal dari kata baru
                    
                        kataCount++; //"kataCount" ditambah karena menemukan awal kata
                        inWord=1; //tandai sedang berada di dalam kata, agar huruf berikutnya dalam kata yang sama tidak dihitung lagi
                    } else if(ket[i]==' '){ //jika ketemu spasi, 
                        inWord=0; //tandai bahwa kata sebelumnya sudah selesai, sehingga huruf pertama setelah spasi bisa dihitung sebagai kata baru
                    }
                }
                if(kataCount > 1){ //description (ket) dianggap valid (benar) jika jumlah kata lebih dari 1
                    validz=1;
                } else { //description (ket) dianggap tidak valid (salah) karena hanya 1 kata atau kosong
                    validz=0; 
                }
                if(validz) break; //jika validz bernilai 1 (true), keluar dari loop (input deskripsi diterima)
            }

            printf("\n");
            root=insert(root,kata,ket); //memasukkan slang word (kata) dan deskripsinya (ket) ke dalam struktur trie agar bisa dicari dan ditampilkan lagi nanti
            printf("Press enter to continue...");
            getchar();
            system("cls"); //bersihkan layar agar menu tampil rapi lagi
        }

        else if(menuChoice==2){ //jika user memilih menu 2
            char kata[1200]; //deklarasi array untuk menyimpan slang word yang ingin dicari
            int valid=0; //penanda untuk mengecek apakah input valid
            while(1){ //infinite loop sampai user memasukkan input yang valid
                printf("Input a slang word to be searched [Must be more than 1 characters and contains no space]: ");
                scanf("%[^\n]",kata); //membaca satu baris input (termasuk spasi), sampai newline
                getchar(); //mengambil newline ('\n') dari buffer agar tidak mengganggu input berikutnya
                int len=strlen(kata); //menghitung panjang "kata"
                valid=1; //asumsikan valid terlebih dahulu
                if(len<=1){ //tidak valid jika panjang kurang dari atau sama dengan 1
                    valid=0; //maka tidak valid (valid=0)
                }
                for(int i=0;i<len;i++){ //looping sebanyak panjang kata
                    if(kata[i]==' '){ //jika terdapat spasi
                        valid=0; //maka tidak valid (valid=0)
                        break; //hentikan pengecekan karena sudah pasti tidak valid
                    }
                }
                if(valid) break; //keluar dari loop jika input sudah valid (valid=1), jika tidak valid (valid=0) ulangi input
            }

            struct Node* hasil=search(root,kata); //memanggil fungsi search untuk mencari kata di dalam struktur data (trie)
    		//hasil akan menunjuk ke node jika ditemukan, atau NULL jika tidak
           
		    if(hasil==NULL){ //jika tidak ditemukan, tampilkan pesan bahwa "kata" tidak ada
                printf("\nThere is no word \"%s\" in the dictionary.\n",kata); //print error message di terminal
            } else { //jika ditemukan, tampilkan "kata" dan deskripsinya
                printf("\nSlang word  : %s\n",kata); //menampilkan slang word yang dimasukkan user (variabel "kata")
                printf("Description : %s\n\n",hasil->ket); //menampilkan deskripsi slang word yang tersimpan di trie (variabel "ket" dari node hasil)
            }
            printf("Press enter to continue...");
            getchar();
            system("cls"); //bersihkan layar agar menu tampil rapi lagi
        }

        else if(menuChoice==3){ //jika user memilih menu 3
            char pref[1200]; //deklarasi array untuk  prefix (awalan kata) yang ingin dicari
            int valid=0; //penanda untuk mengecek apakah input valid
            while(1){ //infinite loop sampai user memasukkan prefix yang valid
                printf("Input a prefix to be searched: ");
                scanf("%[^\n]",pref); //membaca satu baris input (termasuk spasi), sampai newline
                getchar(); //mengambil newline ('\n') dari buffer agar tidak mengganggu input berikutnya
                int len=strlen(pref); //menghitung panjang "pref"
                valid=1; //asumsikan valid terlebih dahulu
                if(len<1){ //tidak valid jika input kosong (minimal harus 1 karakter)
                    valid=0; 
                }
                for(int i=0;i<len;i++){ //loop sebanyak panjang "pref"
                    if(pref[i]==' '){ //jika "pref" mengandung spasi,
                        valid=0; //maka tidak valid (valid=0)
                        break; //hentikan pengecekan karena sudah pasti tidak valid
                    }
                }
                if(valid) break; // keluar dari loop jika input ("pref") valid
       			// jika tidak, ulangi input
            }
            printPref(root,pref); //menjalankan fungsi printPref untuk menampilkan semua slang word dalam trie
			//yang dimulai dengan awalan (pref) yang dimasukkan user
			
            printf("\nPress enter to continue...");
            getchar();
            system("cls"); //bersihkan layar agar menu tampil rapi lagi
        }

        else if(menuChoice==4){ //jika user memilih menu 4
            char buffer[2800]; //deklarasi array untuk  prefix (awalan kata) yang ingin dicari
            int printed=0; //penanda untuk mengecek apakah ada data yang berhasil ditampilkan
   			//(0 = belum ada yang dicetak, 1 = sudah ada)
   			
            viewAll(root,buffer,0,&printed); //fungsi viewAll digunakan untuk menampilkan semua slang word dalam trie
			//buffer digunakan untuk menyusun kata huruf demi huruf selama traversal,
			//0 menunjukkan posisi awal buffer (kata masih kosong),
			//&printed digunakan sebagai penanda apakah ada data yang berhasil ditampilkan
			
            if(printed==0){ //jika tidak ada data yang ditampilkan, maka trie masih kosong
                printf("\nThere is no slang word yet in the dictionary."); //print error message di terminal
            }
            printf("\nPress enter to continue...");
            getchar();
            system("cls"); //bersihkan layar agar menu tampil rapi lagi
        }

        else if(menuChoice==5){ //jika user memilih menu 5
            printf("Thank you... Have a nice day :)\n"); //print message di terminal
            break; //hentikan loop utama agar program selesai (mengakhiri program)
        }
    }
    return 0;
}

