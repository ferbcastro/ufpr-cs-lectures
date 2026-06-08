int main ()
{
    struct deque d;
    struct nodo aux;

    iniciaDeque (&d);
    insereDequeFim (&d, 2);
    insereDequeIni (&d, 1);
    insereDequeFim (&d, 3);
    imprimeDeque (&d);
    removeDequeFim (&d, &aux);
    imprimeDeque (&d);
    tamanhoDeque (&d);
    apagaDeque (&d);

    return 0;
}