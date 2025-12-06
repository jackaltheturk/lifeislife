#include "life.h"

void f_data(t_data* data)  //klasik array map free birsey yok
{
	for(int i = 0; i < data->he; i++)
	{
		if(data->map[i])
			free(data->map[i]);
	}
	free(data->map);
}

void initdata(t_data* data,char **argv)  //klasik init,map yer acma kolay 
{										//ilk parametre tahta genişlik ikinci uzunluk dikkat et
	data->wi = atoi(argv[1]);
	data->he = atoi(argv[2]);
	data->turn = atoi(argv[3]);
	
	data->map = malloc(sizeof(char*)*data->he);
	
	for(int i = 0 ;i < data->he;i++)
	{
		data->map[i] = malloc(sizeof(char)*data->wi);
		for(int j = 0;j < data->wi; j++)
			data->map[i][j] = ' ';
	}
}

void printmap(t_data *data) //klasik ekrana basma kolay
{
	for(int i = 0 ;i < data->he;i++)
	{
		for(int j = 0;j < data->wi; j++)
			putchar(data->map[i][j]);
		putchar('\n');	
	}
}

void draw(t_data *data ) //kalem yazma işlemi fd sıfır olacak karıstırma :)
{
	int i = 0;
	int j = 0;
	int flag = -1;
	int put;
	char buffer;
	while(read(0,&buffer,1)== 1)
	{
		put = 1;
		switch (buffer)   //switch yazım syntaxına dikkat
		{
			case 'w':
				if(i > 0)
					i--;
				break;
			case 's':
				if(i < data->he - 1)
					i++;
				break;
			case 'a':
				if(j > 0)
					j--;
				break;
			case 'd':
				if(j < data->wi - 1)
					j++;
				break;
			case 'x':
				flag = -flag;
				break;
			default :     //alakasız bir harf varsa yazma birsey
				put = 0;
				break;
		}
		if(flag == 1 && put == 1)   
			data->map[i][j] = 'O';
	}
}
int ncalculate(t_data* data, int i, int j) //kendisi haric etrafındaki yerlerde kac hucre var tablo dahilinde
{
	int count = 0;
	
	for(int fi = -1 ;fi < 2;fi ++)
	{
		for(int fj = -1 ;fj < 2;fj ++)
		{
			if(fi ==0 && fj == 0)   //buralara dikkat en cok buralarda sorun cıkıyor yaparken
				continue;
			int curi=  fi+ i;
			int curj = fj +j;
			if(curi >=0 && curj >= 0 && curi < data->he && curj < data->wi)
			{
				if(data->map[curi][curj]== 'O')
					count++;
			}
		}
	}	
	return count; //önüne print count yapıp hatalı sayıp saymadıgını kontrol edebilirsin
}

void play(t_data *data)
{
	int cal;  //mevcut konumun komsu sayısını tutacaz
	char** temp = (char**)malloc((data->he) * sizeof(char *));  //bir sonkari tahta icin yer hazırla

	for(int i = 0; i < data->he; i++)
		temp[i] = (char *)malloc((data->wi) * sizeof(char));
	
	for(int i = 0 ;i < data->he;i++)
		for(int j = 0;j < data->wi; j++)
		{
			cal = ncalculate(data,i,j);
			if(data->map[i][j] == ' ')
			{
				if (3 == cal)
					temp[i][j] = 'O';
				else
					temp[i][j] = ' ';
			}
			else
				if (3 == cal || 2 == cal )
					temp[i][j] = 'O';
				else
					temp[i][j] = ' ';
		}
	f_data(data);
	data->map = temp;
}


int main (int argc ,char **argv)  //basit main
{
	if(argc != 4)
		return 1;

	t_data data;

	initdata(&data,argv);
	draw(&data);
	for(int i = 0;i <data.turn; i++)
		play(&data);
	printmap(&data);
	f_data(&data);
}