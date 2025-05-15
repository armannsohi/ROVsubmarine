#include <QApplication>
#include <QLabel>
#include <QMainWindow>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>

#include "custom-widgets/ReactiveLabel.h"
#include "custom-widgets/StylesheetLoader.h"
#include "custom-widgets/QFlightControls/qfi/qfi_HI.h"
#include "custom-widgets/QFlightControls/qfi/qfi_AI.h"

#include "custom-widgets/TempBarWidget.h"

int main(int argc, char *argv[]){
    QApplication app(argc, argv);
    StylesheetLoader::load_stylesheet(app, ":/main_styles.qss");

    QMainWindow main_window;
    main_window.resize(600, 400);

    
    QWidget* centralWidget = new QWidget(&main_window);
    QVBoxLayout* vlayout = new QVBoxLayout(centralWidget);

   
    QHBoxLayout* hlayout = new QHBoxLayout();


    qfi_AI* ai = new qfi_AI(centralWidget);
    

    qfi_HI* hi = new qfi_HI(centralWidget);

	TemperatureBar* tempBar = new TemperatureBar(centralWidget);
tempBar->setFixedSize(60, 200);   // or whatever size you like
tempBar->set_temperature(34.2);    // Set current temp
hlayout->addWidget(tempBar);
       
	

    hlayout->addWidget(ai);
    hlayout->addWidget(hi);

    ReactiveLabel* label = new ReactiveLabel("Hello Qt6", centralWidget);
    label->setAlignment(Qt::AlignCenter);

    vlayout->addLayout(hlayout);
    vlayout->addWidget(label);

    main_window.setCentralWidget(centralWidget);

    main_window.show();
	ai->setFixedSize(200, 200); 
    ai->setPitch(24.0);          
    ai->setRoll(-10.0); 

	hi->setFixedSize(200, 200);
    //hi->setHeading(123.0);   

	hi->redraw();
	ai->redraw();

    return app.exec();
}
