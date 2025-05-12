#include<QApplication>
#include<QLabel>
#include<QMainWindow>

#include "custom-widgets/ReactiveLabel.h"

int main(int argc, char *argv[]){
	QApplication app(argc,argv);

	QMainWindow main_window;
	main_window.resize(600,400);

	ReactiveLabel* label = new ReactiveLabel("Hello Qt6",&main_window);
	
	label->setAlignment(Qt::AlignCenter);
	
	main_window.setCentralWidget(label);
	main_window.show();
	
	return app.exec();
}
