int a = 1;
int b = 2;
// for testing we use pointers to integers
int *p = &a;
int *q = &b;

void swap_pointers(void **p, void **q)
{
void *temp = *p; //inhoud van p is een pointer naar a en dat steek je in temp (wat dan ook een pointer moet zijn dus * zetten)
*p = *q; // hier wissel je gewoon
*q = temp; // laatste wissel
}
int main (void)
{
int *ptrp = (int *)malloc(sizeof(int));
int *ptrq = (int *)malloc(sizeof(int));
printf("address of p = %p and q = %p\n", p, q);
// prints p = &a and q = &b
swap_pointers(&p,&q);
printf("address of p = %p and q = %p\n", p, q);
// prints p = &b and q = &a
return 0;
}
