#include <stdio.h>
#include <stdlib.h>
struct student {
	int id;
	char name[20];
	double score[2];
};

void input(int n,struct student*p);
void output(int n,struct student*p);
void write(FILE *fp,struct student*p,int n);
void get(FILE *fp,struct student*p,int n);

int main() {
	int stay=0;
	int open1=0;
	int open2=0;
	double choice=0;   //考虑到用户输入小数情况，必须先接收用户输入的小数（只有数据类型为double时才能做到），再通过检验告知用户输入错误。 
	struct student*p=NULL;
	char filename[20];
	int n=0;
	FILE *fp=NULL;
	while(1) {
		if(open1==0&&open2==0) {
			puts("1-输入学生信息至结构体，4-退出程序");
			scanf("%lf",&choice);
			if((int)choice!=choice) {
				puts("输入违规，已为您暂停服务。");
				exit(10087); 			
			}
			if(choice!=1&&choice!=4) {
				puts("输入违规，已为您暂停服务。");
				exit(10086);
			}
		}
		else if(open1==1&&open2==0) {
			puts("1-重置结构体内的学生信息，2-把结构体的学生信息录入文件，4-退出程序");
			scanf("%lf",&choice);
			if((int)choice!=choice) {
				puts("输入违规，已为您暂停服务。");
				exit(10087); 			
			}
			if(choice!=1&&choice!=4&&choice!=2) {
				puts("输入违规，已为您暂停服务。");
				exit(10086);
			}
		}
		else {
			puts("3-在屏幕上显示文件内存储的学生信息并选择保留文件内的前若干个结构体，4-退出程序");
			scanf("%lf",&choice);
			if((int)choice!=choice) {
				puts("输入违规，已为您暂停服务。");
				exit(10087); 			
			}
			if(choice!=4&&choice!=3) {
				puts("输入违规，已为您暂停服务。");
				exit(10086);
			}
		}

		switch((int)choice) {
		case 1: {
			free(p);
			puts("你想将几个学生的信息输入结构体数组？");
			scanf("%d",&n);
			p= (struct student*) malloc(sizeof (struct student)*n);
			if(p==NULL) {
				puts("main函数case 1处，分配堆内存失败！");
				exit(3);
			}
			input(n,p);
			open1=1;
			break;
		}

		case 2: {
			int error3=0;
			puts("你想把结构体数组内的信息导入哪个文件？");
			scanf("%s",filename);
			getchar();
			fp=fopen(filename,"wb");
			if(fp==NULL) {
				puts("main函数的case 2处，文件打开失败");
				exit(4);
			}
			write(fp,p,n);
			open2=1;
			error3=fclose(fp);
			fp=NULL;
			if(error3==EOF) {
				puts("main函数的case 2处，文件关闭失败");
				exit(5);
			}
			break;
		}

		case 3: {
			int error4=0,error5=0;
			free(p);
			p=NULL;
			p=(struct student*)malloc(sizeof (struct student)*n);
			if(p==NULL) {
				puts("main函数的case 3处，堆内存分配失败！");
				exit(12);
			}
			fp=fopen(filename,"rb");
			if(fp==NULL) {
				puts("main函数的case 3处，文件打开失败！");
				exit(6);
			}
			get(fp,p,n);
			output(n,p);
			error4=fclose(fp);
			fp=NULL;
			if(error4==EOF) {
				puts("main函数的case 3处，文件关闭失败");
				exit(7);

			}
			puts("你要选择保留前多少个结构体？");
			scanf("%d",&stay);
			if(stay>n||stay<0) {
				puts("输入不合理");
				exit(15);

			}
			fp=fopen(filename,"wb");
			if(fp==NULL) {
				puts("main函数的case 3处，文件打开失败");
				exit(8);
			}
			write(fp,p,stay);
			n=stay;
			error5=fclose(fp);
			fp=NULL;
			if(error5==EOF) {
				puts("main函数的case 3处，文件关闭失败");
				exit(11);
			}
			break;
		}

		default:
			break;
		}
		if(choice!=1&&choice!=2&&choice!=3)
			break;

	}
	free(p);
	return 0;
}

void input(int n,struct student*p) {
	printf("一共要输入%d名学生的信息。\n",n);
	for(int i=0; i<n; i++) {
		puts("输入学号：");
		scanf("%d",&p[i].id);
		getchar();
		puts("输入姓名：");
		fgets(p[i].name,20,stdin);
		for(int j=0; j<20; j++) {
			if(p[i].name[j]=='\n') {
				p[i].name[j]=0;
				break;
			}
		}
		puts("输入两科成绩：");
		for(int j=0; j<2; j++) {
			scanf("%lf",&p[i].score[j]);
		}
	}
}

void output(int n,struct student*p) {
	printf("输出%d名学生的信息。\n",n);
	for(int i=0; i<n; i++) {
		puts("输出学号：");
		printf("%d\n",p[i].id);
		puts("输出姓名：");
		puts(p[i].name);
		puts("输出两科成绩：");
		for(int j=0; j<2; j++) {
			printf("%f\n",p[i].score[j]);
		}
	}
}


void write(FILE *fp,struct student*p,int n) {
	int error1=-100;
	for(int i=0; i <n; i++) {
		error1=(int)fwrite(&p[i],sizeof (struct student),1,fp);
		if(error1<1) {
			puts("write函数处，写入文件失败！");
			exit(1);
		}
	}
}

void get(FILE*fp,struct student*p,int n) {
	int error2=-100;
	error2= fread(p,sizeof (struct student),n,fp);
	if(error2<n) {
		puts("get函数处，读取文件失败！");
		exit(2);
	}
}
