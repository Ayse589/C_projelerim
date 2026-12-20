#include<stdio.h>
#include<stdlib.h>
struct queue {
	int rear, size, front;
	unsigned  capacity;
	int* array;

};
struct  queue* createQueue(unsigned capacity) {
	struct queue* yeni = (struct queue*)malloc(sizeof(struct queue));
	yeni->capacity = capacity;
	yeni->front = yeni->size = 0;
	yeni->rear = yeni->capacity - 1;
	yeni->array = (int*)malloc(sizeof(int) * capacity);
	return yeni;
}

//struct stack* createstack(unsigned ck) {
//	struct stack* yeni1 = (struct stack*)malloc(sizeof(struct stack));
//	yeni1->capacity = ck;
//	yeni1->top = -1;
//	yeni1->array = (int*)malloc(sizeof(int) * ck);
//	return yeni1;
//}

int isFull(struct queue* kl) {
	if (kl->size == kl->capacity - 1) {
		return 1;
	}
	else return 0;
}
int isEmpty(struct queue* kl){
		return (kl->size == 0);
	}

void enqueue(struct queue* kl ,int x) {
	if (isFull(kl)) {
		printf("Kuyruk dolu, eleman eklenemiyor!\n");
		return;
	}
	kl->rear = (kl->rear + 1) % (kl->capacity);
	kl->array[kl->rear] = x;
	kl->size = kl->size + 1;

}
int dequeue(struct queue* kl) {
	if (isEmpty(kl)) {
		printf("Kuyruk bos, eleman cekilemiyor!\n");
		return -1;

	}
	int alinan = kl->array[kl->front];
	kl->front = (kl->front + 1) % kl->capacity;
	kl->size = kl->size - 1;
	return alinan;
}
void printQueue(struct queue* kl) {
	if (isEmpty(kl)) {
		printf("Kuyruk bos.\n");
		return;
	}

	for (int i = 0; i < kl->size; i++) {
		int index = (kl->front + i) % kl->capacity;
		printf("%d\n", kl->array[index]);
	}
	printf("\n");
}

void reverse(struct queue* x) { // tersten yazdıralım
	if (isEmpty(x)) { // boş mu
		return;
	}
	int verilerimiz = dequeue(x); // önce veri çekelim
	reverse(x);                   // fonksiyonu çağırıp yığın oluşturalım
	enqueue(x, verilerimiz);

	// elelmanları tersten sırala
}



// şimdi boyutu ölçelim
int sizeQueue(struct queue* x)
{
	if (isEmpty(x))
		return 0;
	int al = dequeue(x);             // veriyi çekelim
	int sayac = 1 + sizeQueue(x);   // her veri sonucu bir tane artır

	enqueue(x, al);               // silinenleri geri yükleyelim
	return sayac;
}

int fmax(struct queue* x)
{
	if (isEmpty(x))
		return -1;
	int max = dequeue(x);     // ilk veriyi çek
	int tempmax = fmax(x);   // geri kalanların maksimumunu bul
	if (tempmax > max)
		max = tempmax;
	enqueue(x, max);      // veriyi geri ekle
	return max;
}
int main() {
	struct queue* k2 = createQueue(30);
	enqueue(k2, 5);
	enqueue(k2, 10);
	enqueue(k2, 15);
	printQueue(k2);

	reverse(k2);
	printQueue(k2);

	printf("Boyut: %d\n", sizeQueue(k2));
	printf("Maksimum: %d\n", fmax(k2));

		free(k2 ->array);
		free(k2);
	return 0;
}

//
//front: Kuyruktan ilk çıkacak elemanın dizi indeksini tutar(başlangıçta 0).
//
//rear : Kuyruğa son eklenen elemanın dizi indeksini tutar.
//
//size : Kuyruktaki güncel eleman sayısını tutar(başlangıçta 0).
//
//capacity : Dizinin alabileceği maksimum eleman sayısı.
//
//array : Elemanların saklandığı dinamik tamsayı dizisi
