#pragma once
#include"Nodo.h"
template<class T>
class Lista
{
private:
	Nodo<T>* primerNodo;
	int tam;
public:
	Lista();
	~Lista();
	void registrar(T* dato);
	T* buscar(T* dato);
	T* obtener(int pos);
	string toJson(string(*f)(T*));
	void ordenar(bool(*f)(T*, T*));
	void eliminar(T* dato);
	int getTam();

};

template<class T>
inline Lista<T>::Lista()
{
	primerNodo = NULL;
	tam = 0;
}

template<class T>
inline Lista<T>::~Lista()
{
}

template<class T>
inline void Lista<T>::registrar(T* dato)
{
	if (primerNodo == NULL)
		primerNodo = new Nodo<T>(dato);
	else
	{
		Nodo<T>* tmp = primerNodo;
		while (tmp->getSig() != NULL)
		{
			tmp = tmp->getSig();
		}
		tmp->crearSig(dato);
	}
	tam++;
}

template<class T>
inline T* Lista<T>::buscar(T* dato)
{
	Nodo<T>* tmp = primerNodo;
	while (tmp != NULL)
	{
		if (*(tmp->getDato()) == dato)
		{
			return tmp->getDato();
		}
		tmp = tmp->getSig();
	}
	return NULL;
}

template<class T>
inline T* Lista<T>::obtener(int pos)
{
	Nodo<T>* tmp = primerNodo;
	for (int i = 0; i < pos; i++)
	{
		tmp = tmp->getSig();
	}
	return tmp->getDato();
}

template<class T>
inline string Lista<T>::toJson(string(*f)(T*))
{
	stringstream ss;
	ss << "[";
	Nodo<T>* tmp = primerNodo;
	while (tmp != NULL)
	{
		ss << (*f)(tmp->getDato());
		if (tmp->getSig() != NULL)
		{
			ss << ",";
		}
		tmp = tmp->getSig();
	}
	ss << "]";
	return ss.str();
}

template<class T>
inline void Lista<T>::ordenar(bool(*f)(T*, T*))
{
	if (!primerNodo) return;
	for (Nodo<T>* i = primerNodo; i != NULL; i = i->getSig())
	{
		for (Nodo<T>* j = i->getSig(); j != NULL; j = j->getSig())
		{
			if ((*f)(i->getDato(), j->getDato()))
			{
				swap(i->getDato(), j->getDato());
			}
		}
	}
}
template<class T>
void Lista<T>::eliminar(T* dato)
{
	Nodo <T>* tmp = primerNodo;
	Nodo <T>* ant = NULL;
	while (tmp != NULL)
	{
		if (*(tmp->getDato()) == dato)
		{
			if (ant == NULL)
				primerNodo = tmp->getSig();
			else
				ant->setSig(tmp->getSig());
			delete tmp;
			return;
		}
		ant = tmp;
		tmp = tmp->getSig();
	}
}

template<class T>
inline int Lista<T>::getTam()
{
	return tam;
}

