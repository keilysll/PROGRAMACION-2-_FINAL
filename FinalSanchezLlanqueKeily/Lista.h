#pragma once
#include"Nodo.h"
template<class T>
class Lista
{
private:
	Nodo<T>* preimerNodo;
	int tam;
public:
	Lista();
	~Lista();
	int size();
	void agregar(T* valor);
	T* buscar(string clave);
	string toJson();
	void limpiar();
	void eliminar(string clave);
	T*& obtener(int pos);

};

template<class T>
inline Lista<T>::Lista()
{
	preimerNodo = NULL;
	tam = 0;
}

template<class T>
inline Lista<T>::~Lista()
{
	limpiar();
}

template<class T>
inline int Lista<T>::size()
{
	return tam;
}

template<class T>
inline void Lista<T>::agregar(T* valor)
{
	Nodo<T>* aux = preimerNodo;
	while (aux != NULL)
	{
		if ((aux->getDato()->getClave()) == valor->getClave())
		{
			throw exception(("clave duplicada: "+ valor->getClave()).c_str());
		}
		aux = aux->getSig();
	}

	if (preimerNodo == NULL)
		preimerNodo = new Nodo<T>(valor);
	else
	{
		Nodo<T>* tmp = preimerNodo;
		while (tmp->getSig() != NULL)
		{
			tmp = tmp->getSig();
		}
		tmp->crearSig(valor);
		tam++;
	}
	
}

template<class T>
inline T* Lista<T>::buscar(string clave)
{
	Nodo<T>* tmp = preimerNodo;
	while (tmp != NULL)
	{
		if ((tmp->getDato()->getClave()) == clave)
		{
			return tmp->getDato();
		}
		tmp = tmp->getSig();
	}
	throw exception(("clave no encontrada: " + clave).c_str());
}

template<class T>
inline string Lista<T>::toJson()
{
	stringstream ss;
	ss << "[";
	Nodo<T>* tmp = preimerNodo;
	while (tmp != NULL)
	{
		ss << (tmp->getDato()->toJson());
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
inline void Lista<T>::limpiar()
{
	Nodo<T>* tmp = preimerNodo;
	while (tmp != NULL)
	{
		Nodo<T>* sig = tmp->getSig();
		delete tmp->getDato();
		delete tmp;
		tmp = sig;
	}

	preimerNodo = NULL;
	tam = 0;
}

template<class T>
inline void Lista<T>::eliminar(string clave)
{
	T* dato = buscar(clave);
	if (dato == NULL)
	{
		throw exception(("clave no encontrada: " + clave).c_str());
	}

	if (preimerNodo->getDato()->getClave() == clave)
	{
		preimerNodo = preimerNodo->getSig();
	}
	else
	{
		
		Nodo<T>* ant = preimerNodo;
		Nodo<T>* tmp = preimerNodo->getSig();
		while (tmp != NULL)
		{
			if (tmp->getDato()->getClave() == clave)
			{
				ant->setSig(tmp->getSig());
				return;

			}
			ant = tmp;
			tmp = tmp->getSig();
		}
	}
}

template<class T>
inline T*& Lista<T>::obtener(int pos)
{
	Nodo<T>* tmp = preimerNodo;
	for (int i = 0; i < pos; i++)
	{
		tmp = tmp->getSig();
	}
	return tmp->getDato();
}
