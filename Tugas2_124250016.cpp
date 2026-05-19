#include <iostream>
#include <string>
using namespace std;

struct karyawan {
	int nip;
	string nama;
	string divisi;
	string status;
};

struct Node {
	karyawan data;
	Node *anak_kiri;
	Node *anak_kanan;
};

struct queueNode {
	int nip;
	queueNode *next;
};

struct stackNode {
	int nip;
	string aksi;
	stackNode *next;
};

Node *root = NULL;
queueNode *depan = NULL;
queueNode *belakang = NULL;
stackNode *top = NULL;

Node* buatNode(int nip, string nama, string divisi) {
	Node* baru = new Node;
	baru->data.nip = nip;
	baru->data.nama = nama;
	baru->data.divisi = divisi;
	baru->data.status = "Tidak Cuti";
	baru->anak_kiri = NULL;
	baru->anak_kanan = NULL;
	return baru;
}

void insert(Node*& root, int nip, string nama, string divisi)  {
	if(root == NULL) {
		root = buatNode(nip, nama, divisi);
		cout << "[+] Data karyawan berhasil ditambahkan" << endl;
		return;
	}
	if(nip < root->data.nip) {
		insert(root->anak_kiri, nip, nama, divisi);
	} else if(nip > root->data.nip) {
		insert(root->anak_kanan, nip,nama, divisi);
	} else {
		cout << "NIP sudah terdaftar!" << endl;
	}
}

void tambahKaryawan(int nip, string nama, string divisi) {
	insert(root, nip, nama, divisi);
}

Node* cariKaryawan(Node* root, int nip) {
	if(root == NULL || root->data.nip == nip) {
		return root;
	}
	if(nip < root->data.nip) {
		return cariKaryawan(root->anak_kiri, nip);
	} else {
		return cariKaryawan(root->anak_kanan, nip);
	}
}

void tampilInOrder(Node* root) {
	if(root == NULL) 
	return;
	tampilInOrder(root->anak_kiri);
	cout << "NIP	: " << root->data.nip << endl;
	cout << "Nama	: " << root->data.nama << endl;
	cout << "Divisi	: " << root->data.divisi << endl;
	cout << "Status	: " << root->data.status << endl;
	cout << "---------------------------" << endl;
	
	tampilInOrder(root->anak_kanan);
}

void tampil(Node* root) {
	if(root == NULL) {
		cout << "Belum ada data karyawan"<< endl;
		return;
	}
	cout << "\n---------------------------\n";
	cout << "     DAFTAR KARYAWAN      ";
	cout << "\n---------------------------\n";
	tampilInOrder(root);
}

void push(int nip, string aksi) {
	stackNode *baru = new stackNode;
	baru->nip = nip;
	baru->aksi = aksi;
	baru->next =  top;
	top = baru;
}

stackNode* pop() {
	if(top == NULL) {
		return NULL;
	}
	stackNode *hapus = top;
	top =top->next;
	return hapus;
}

void  enqueue(int nip) {
	queueNode *baru = new queueNode;
	baru->nip = nip;
	baru->next = NULL;
	
	if(depan == NULL) {
		depan = belakang = baru;
	} else {
		belakang->next = baru;
		belakang = baru;
	}
}

int dequeue() {
	if(depan == NULL) {
		return -1;
	}
	int nip = depan->nip;
	queueNode *hapus = depan;
	depan = depan->next;
	
	if(depan == NULL){
		belakang = NULL;
	}
	delete hapus;
	return nip;
}

bool cekCuti(Node* root) {
	if(root == NULL)  {
		return false;
	}
	bool kiri = cekCuti(root->anak_kiri);
	bool kanan = cekCuti(root->anak_kanan);
	
	if(root->data.status == "Cuti" || kiri || kanan) {
		return true;
	}
	return false;
}

void pengajuanCuti(int nip) {
	Node* k = cariKaryawan(root, nip);
	if(k == NULL) {
        cout << "[-] Karyawan tidak ditemukan!" << endl;
        return;
    }
    
    if(k->data.status ==  "Cuti") {
		cout << "[!] Karyawan sedang cuti, pengajuan masuk ke dalam antrian" << endl;
		return;
	}
    
    if(!cekCuti(root)) {
		k->data.status = "Cuti";
		push(nip, "pengajuan");
		cout << "[!] Pengajuan cuti berhasil!" << endl;
		
    } else {
		enqueue(nip);
		cout << "[!] Pengajuan masuk ke dalam antrian cuti" << endl;
	}
}

void selesaiCuti(int nip) {
    Node* k = cariKaryawan(root, nip);
    if(k == NULL) {
        cout << "[-] Karyawan tidak ditemukan!" << endl;
        return;
    }

    if(k->data.status == "Cuti") {
        k->data.status = "Tidak Cuti";
        push(nip, "selesai");
        cout << "[!] Cuti berhasil diselesaikan" << endl;

        if(depan != NULL) {
            int nextNip = dequeue();
            Node* nextK = cariKaryawan(root, nextNip);
        if(nextK != NULL) {
                nextK->data.status = "Cuti";
                cout << "Pengajuan cuti berikutnya langsung diproses dari antrian" << endl;
            }
        }
    } else {
        cout << "[!] Karyawan tidak sedang cuti" << endl;
    }
}

void undo() {
	stackNode* last = pop();
	if(last == NULL) {
		cout << "[-] Tidak ada aksi untuk diundo" << endl;
		return;
	}
	Node* k = cariKaryawan(root, last->nip);	
	 if(k != NULL) {

        if(last->aksi == "pengajuan") {
            k->data.status = "Tidak Cuti";
            cout << "Undo: Status cuti karyawan dibatalkan" << endl;
        } else if(last->aksi == "selesai") {
            k->data.status = "Cuti";
            cout << "Undo: Status cuti karyawan dikembalikan menjadi cuti" << endl;
        }
    }
    delete last;
}

void tampilAntrian() {
	if(depan == NULL) {
		cout << "Antrian kosong" << endl;
		return;
	}
	
	cout << "\n=== DAFTAR ANTRIAN CUTI ===\n";
	queueNode *bantu = depan;
	while(bantu != NULL) {
		Node* k = cariKaryawan(root, bantu->nip);
	if(k != NULL) {
			cout << k->data.nama << " menunggu giliran cuti" << endl;
		}
		bantu = bantu->next;
	}
}

Node* cariTerkecil(Node* root) {
	while(root != NULL && root->anak_kiri != NULL) {
		root = root->anak_kiri;
	}
	return root;
}

Node* hapusKaryawan(Node* root, int nip) {
	if(root == NULL) {
		return NULL;
	}
	if(nip < root->data.nip) {
        root->anak_kiri = hapusKaryawan(root->anak_kiri, nip);
    } else if(nip > root->data.nip) {
        root->anak_kanan = hapusKaryawan(root->anak_kanan, nip);
    } else {
        if(root->anak_kiri == NULL && root->anak_kanan == NULL) {
            delete root;
            root = NULL;
        } else if(root->anak_kiri == NULL) {
            Node* temp = root->anak_kanan;
            delete root;
            root = temp;
        } else if(root->anak_kanan == NULL) {
            Node* temp = root->anak_kiri;
            delete root;
            root = temp;
        } else {
            Node* pengganti = cariTerkecil(root->anak_kanan);
            root->data = pengganti->data;
            root->anak_kanan = hapusKaryawan(root->anak_kanan, pengganti->data.nip);
        }
        cout << "[!] Data karyawan berhasil dihapus" << endl;
    }
    return root;
}

int main() {
	int pilihan = 0;
	do {
		cout << "\n";
        cout << "=============================================\n";
        cout << "|    PT.SYUDUDU - Sistem Pengeloaan Cuti    |\n";
        cout << "=============================================\n";
        cout << "| 1  | Tambah Karyawan                      |\n";
        cout << "| 2  | Tampil Karyawan                      |\n";
        cout << "| 3  | Pengajuan Cuti                       |\n";
        cout << "| 4  | Selesai Cuti                         |\n";
        cout << "| 5  | Hapus Karyawan                       |\n";
        cout << "| 6  | Undo Aksi Terakhir                   |\n";
        cout << "| 7  | Tampil Antrian Cuti                  |\n";
        cout << "| 0  | Keluar                               |\n";
        cout << "=============================================\n";
        cout << "Pilih menu : ";
        cin >> pilihan;
        
       switch(pilihan) {
		   
		   case 1: {
			   int nip;
			   string nama;
			   string divisi;
			   cout << "\nMasukkan NIP  : ";
			   cin >> nip;
			   cin.ignore();
			   cout << "Masukkan Nama   : ";
			   getline(cin, nama);
			   cout << "Masukkan Divisi : ";
			   getline(cin, divisi);
			   tambahKaryawan(nip, nama, divisi);
			   break;
		   }
		   
		   case 2: {
			   tampil(root);
			   break;
		   }
		   
		   case 3: {
			   int nip;
			   cout << "\nMasukkan NIP  : ";
			   cin >> nip;
			   pengajuanCuti(nip);
			   break;
		   }
		   
		   case 4: {
			   int nip;
			   cout << "\nMasukkan NIP  : ";
			   cin >> nip;
			   selesaiCuti(nip);
			   break;
		   }
		   
		   case 5: {
			   int nip;
			   cout << "\nMasukkan NIP  : ";
			   cin >> nip;
			   if(cariKaryawan(root, nip) == NULL) {
				   cout << "[!] KAryawan tidak ditemukan!" << endl;
			   } else {
				   root = hapusKaryawan(root, nip);
			   }
			   break;
		   }
		   
		   case 6:
		   undo();
		   break;
		   
		   case 7: 
		   tampilAntrian();
		   break;
		   
		   case 8: 
		   cout << "\nTerima Kasih telah menggunakan sistem!" << endl;
		   break;
		   
		   default:
		   cout << "\nPilihan tidak valid!" << endl;
	   }
   } while(pilihan != 0);
		return 0;
}
