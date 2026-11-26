/*
  Copyright 2001 Christian Aue, Abdeladim Benkacem, Jens Busch,
                 Michael Gregorius, Andree Ross, Abdallah Salah Raiyan,
                 Daniel Sawitzki, Volker Strunk, Holger Tuerk,
                 Mihai-Christian Varcol, Jens Ziegler

  This file is part of Sigel.

  Sigel is free software; you can redistribute it and/or modify
  it under the terms of the GNU General Public License as published by
  the Free Software Foundation; either version 2 of the License, or
  (at your option) any later version.

  Sigel is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
  GNU General Public License for more details.

  You should have received a copy of the GNU General Public License
  along with Sigel; if not, write to the Free Software
  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
*/
#include <qapplication.h>
#include <QCloseEvent>
#include <QList>
#include <qmessagebox.h>
#include <QIcon>
#include <qpixmap.h>
#include <qstatusbar.h>
#include <qfontdialog.h>

#include "SIGEL_MasterGUI/SIG_MainWindow.h"
#include "SIGEL_MasterGUI/SIG_InfoBox.h"
#include "SIGEL_MasterGUI/SIG_LoggedWarningsDialog.h"
#include "SIGEL_Tools/SIG_Version.h"

#include <cstdlib>

namespace SIGEL_MasterGUI
{

SIG_MainWindow::SIG_MainWindow( QWidget *parent, Qt::WindowFlags f ) : QMainWindow( parent, f )
{
	// A toolbar has one icon size. 25 is the largest of the small pixmaps,
	// so no pixmap is drawn larger than its own size.
	setIconSize( QSize( 25, 25 ) );

	QString sigelRoot( std::getenv( "SIGEL_ROOT" ) );

	resize( 1280, 860 );

	// The Makefile compiles this file again whenever any other SIGEL object is
	// compiled, so the date is the latest build's.
	setWindowTitle( QString( "SIGEL %1 (built %2 %3)" )
			.arg( SIGEL_Tools::SIG_Version::number, __DATE__, __TIME__ ) );

	createWidgets( sigelRoot );

	createActions( sigelRoot );

	createMenus();

	createToolBars();

	QObject::connect( experimentListView,
			SIGNAL( isNotEmpty( bool ) ),
			this,
			SLOT( slotEnableNoExperimentActions( bool ) ) );

	QObject::connect( experimentListView,
			SIGNAL( isNotEmpty( bool ) ),
			this,
			SLOT( slotShowEmpty( bool ) ) );

	QObject::connect( experimentListView,
			SIGNAL( evolutionNotRunning( bool ) ),
			this,
			SLOT( slotEnableEvolutionRunningActions( bool ) ) );

	QObject::connect( experimentListView,
			SIGNAL( currentExperimentChanged() ),
			this,
			SLOT( slotCurrentExperimentChanged() ) );

	statusBar()->showMessage( "Ready.", 5000 );

	// A child of this window, which deletes it.
	new SIG_LoggedWarningsDialog( this );
}

void SIG_MainWindow::createActions( const QString &sigelRoot )
{
	// create the new experiment action
	QIcon icon_newExperimentAction( QPixmap( sigelRoot + "/pixmaps/newExperimentSmall.xpm" ) );
	icon_newExperimentAction.addPixmap( QPixmap( sigelRoot + "/pixmaps/newExperimentLarge.xpm" ) );
	newExperimentAction = new QAction( icon_newExperimentAction, "&New Experiment", this );
	newExperimentAction->setToolTip( "New" );
	newExperimentAction->setIconText( "New" );
	newExperimentAction->setShortcut( Qt::CTRL | Qt::Key_N );
	QObject::connect( newExperimentAction,
			SIGNAL( triggered() ),
			experimentListView,
			SLOT( slotNewExperiment() ) );
	newExperimentAction->setStatusTip( "Creates a new experiment." );

	cloneExperimentAction = new QAction( "&Clone Experiment (Empty Pool)...", this );
	QObject::connect( cloneExperimentAction,
			SIGNAL( triggered() ),
			experimentListView,
			SLOT( slotCloneExperiment() ) );
	cloneExperimentAction->setStatusTip( "Copies the selected experiment into a new file, with an empty pool and no history." );

	renameExperimentAction = new QAction( "&Rename Experiment...", this );
	renameExperimentAction->setToolTip( "Rename" );
	renameExperimentAction->setIconText( "Rename" );
	renameExperimentAction->setShortcut( Qt::CTRL | Qt::Key_R );
	QObject::connect( renameExperimentAction,
			SIGNAL( triggered() ),
			experimentListView,
			SLOT( slotRenameExperiment() ) );
	renameExperimentAction->setStatusTip( "Renames the currently selected experiment." );

	QIcon icon_deleteExperimentAction( QPixmap( sigelRoot + "/pixmaps/deleteExperimentSmall.xpm" ) );
	icon_deleteExperimentAction.addPixmap( QPixmap( sigelRoot + "/pixmaps/deleteExperimentLarge.xpm" ) );
	deleteExperimentAction = new QAction( icon_deleteExperimentAction, "&Delete Experiment", this );
	deleteExperimentAction->setToolTip( "Delete" );
	deleteExperimentAction->setIconText( "Delete" );
	deleteExperimentAction->setShortcut( Qt::CTRL | Qt::Key_D );
	QObject::connect( deleteExperimentAction,
			SIGNAL( triggered() ),
			experimentListView,
			SLOT( slotDeleteExperiment() ) );
	deleteExperimentAction->setStatusTip( "Deletes the selected experiment." );

	QIcon icon_openExperimentAction( QPixmap( sigelRoot + "/pixmaps/openExperimentSmall.xpm" ) );
	icon_openExperimentAction.addPixmap( QPixmap( sigelRoot + "/pixmaps/openExperimentLarge.xpm" ) );
	openExperimentAction = new QAction( icon_openExperimentAction, "&Open Experiment...", this );
	openExperimentAction->setToolTip( "Open" );
	openExperimentAction->setIconText( "Open" );
	openExperimentAction->setShortcut( Qt::CTRL | Qt::Key_O );
	QObject::connect( openExperimentAction,
			SIGNAL( triggered() ),
			experimentListView,
			SLOT( slotLoadExperiment() ) );
	openExperimentAction->setStatusTip( "Opens an experiment." );

	QIcon icon_saveExperimentAction( QPixmap( sigelRoot + "/pixmaps/saveExperimentSmall.xpm" ) );
	icon_saveExperimentAction.addPixmap( QPixmap( sigelRoot + "/pixmaps/saveExperimentLarge.xpm" ) );
	saveExperimentAction = new QAction( icon_saveExperimentAction, "&Save Experiment", this );
	saveExperimentAction->setToolTip( "Save" );
	saveExperimentAction->setIconText( "Save" );
	saveExperimentAction->setShortcut( Qt::CTRL | Qt::Key_S );
	QObject::connect( saveExperimentAction,
			SIGNAL( triggered() ),
			experimentListView,
			SLOT( slotSaveExperiment() ) );
	saveExperimentAction->setStatusTip( "Saves the selected experiment." );

	saveExperimentAsAction = new QAction( "Save Experiment &As...", this );
	QObject::connect( saveExperimentAsAction,
			SIGNAL( triggered() ),
			experimentListView,
			SLOT( slotSaveExperimentAs() ) );
	saveExperimentAsAction->setStatusTip( "Saves the selected experiment under a new name." );

	// create the import actions
	importGPParametersAction = new QAction( "GP Parameters...", this );
	importGPParametersAction->setToolTip( "Import GP Parameters" );
	importGPParametersAction->setIconText( "Import GP Parameters" );
	importGPParametersAction->setShortcut( Qt::CTRL | Qt::SHIFT | Qt::Key_G );
	QObject::connect( importGPParametersAction,
			SIGNAL( triggered() ),
			experimentListView,
			SLOT( slotGPParametersImport() ) );

	importSimulationParametersAction = new QAction( "Simulation Parameters...", this );
	importSimulationParametersAction->setToolTip( "Import Simulation Parameters" );
	importSimulationParametersAction->setIconText( "Import Simulation Parameters" );
	importSimulationParametersAction->setShortcut( Qt::CTRL | Qt::SHIFT | Qt::Key_S );
	QObject::connect( importSimulationParametersAction,
			SIGNAL( triggered() ),
			experimentListView,
			SLOT( slotSimulationParametersImport() ) );

	importLanguageParametersAction = new QAction( "Language Parameters...", this );
	importLanguageParametersAction->setToolTip( "Import Language Parameters" );
	importLanguageParametersAction->setIconText( "Import Language Parameters" );
	importLanguageParametersAction->setShortcut( Qt::CTRL | Qt::SHIFT | Qt::Key_L );
	QObject::connect( importLanguageParametersAction,
			SIGNAL( triggered() ),
			experimentListView,
			SLOT( slotLanguageParametersImport() ) );

	importEnvironmentAction = new QAction( "Environment...", this );
	importEnvironmentAction->setToolTip( "Import Environment" );
	importEnvironmentAction->setIconText( "Import Environment" );
	importEnvironmentAction->setShortcut( Qt::CTRL | Qt::SHIFT | Qt::Key_E );
	QObject::connect( importEnvironmentAction,
			SIGNAL( triggered() ),
			experimentListView,
			SLOT( slotEnvironmentImport() ) );

	importPopulationAction = new QAction( "Population...", this );
	importPopulationAction->setToolTip( "Import Population" );
	importPopulationAction->setIconText( "Import Population" );
	importPopulationAction->setShortcut( Qt::CTRL | Qt::SHIFT | Qt::Key_P );
	QObject::connect( importPopulationAction,
			SIGNAL( triggered() ),
			experimentListView,
			SLOT( slotPopulationImport() ) );

	importRobotAction = new QAction( "Robot...", this );
	importRobotAction->setToolTip( "Import Robot" );
	importRobotAction->setIconText( "Import Robot" );
	importRobotAction->setShortcut( Qt::CTRL | Qt::SHIFT | Qt::Key_R );
	QObject::connect( importRobotAction,
			SIGNAL( triggered() ),
			experimentListView,
			SLOT( slotRobotImport() ) );

	importProgramAction = new QAction( "Program...", this );
	importProgramAction->setToolTip( "Import Program" );
	importProgramAction->setIconText( "Import Program" );
	importProgramAction->setShortcut( Qt::CTRL | Qt::SHIFT | Qt::Key_K );
	QObject::connect( importProgramAction,
			SIGNAL( triggered() ),
			experimentListView,
			SLOT( slotProgramImport() ) );

	importIndividualAction = new QAction( "Individual...", this );
	importIndividualAction->setToolTip( "Import Individual" );
	importIndividualAction->setIconText( "Import Individual" );
	importIndividualAction->setShortcut( Qt::CTRL | Qt::SHIFT | Qt::Key_L );
	QObject::connect( importIndividualAction,
			SIGNAL( triggered() ),
			experimentListView,
			SLOT( slotIndividualImport() ) );

	exportGPParametersAction = new QAction( "GP Parameters...", this );
	exportGPParametersAction->setToolTip( "Export GP Parameters" );
	exportGPParametersAction->setIconText( "Export GP Parameters" );
	exportGPParametersAction->setShortcut( Qt::CTRL | Qt::ALT | Qt::Key_G );
	QObject::connect( exportGPParametersAction,
			SIGNAL( triggered() ),
			experimentListView,
			SLOT( slotGPParametersExport() ) );

	exportSimulationParametersAction = new QAction( "Simulation Parameters...", this );
	exportSimulationParametersAction->setToolTip( "Export Simulation Parameters" );
	exportSimulationParametersAction->setIconText( "Export Simulation Parameters" );
	exportSimulationParametersAction->setShortcut( Qt::CTRL | Qt::ALT | Qt::Key_S );
	QObject::connect( exportSimulationParametersAction,
			SIGNAL( triggered() ),
			experimentListView,
			SLOT( slotSimulationParametersExport() ) );

	exportLanguageParametersAction = new QAction( "Language Parameters...", this );
	exportLanguageParametersAction->setToolTip( "Export Language Parameters" );
	exportLanguageParametersAction->setIconText( "Export Language Parameters" );
	exportLanguageParametersAction->setShortcut( Qt::CTRL | Qt::ALT | Qt::Key_L );
	QObject::connect( exportLanguageParametersAction,
			SIGNAL( triggered() ),
			experimentListView,
			SLOT( slotLanguageParametersExport() ) );

	exportEnvironmentAction = new QAction( "Environment...", this );
	exportEnvironmentAction->setToolTip( "Export Environment" );
	exportEnvironmentAction->setIconText( "Export Environment" );
	exportEnvironmentAction->setShortcut( Qt::CTRL | Qt::ALT | Qt::Key_E );
	QObject::connect( exportEnvironmentAction,
			SIGNAL( triggered() ),
			experimentListView,
			SLOT( slotEnvironmentExport() ) );

	exportPopulationAction = new QAction( "Population...", this );
	exportPopulationAction->setToolTip( "Export Population" );
	exportPopulationAction->setIconText( "Export Population" );
	exportPopulationAction->setShortcut( Qt::CTRL | Qt::ALT | Qt::Key_P );
	QObject::connect( exportPopulationAction,
			SIGNAL( triggered() ),
			experimentListView,
			SLOT( slotPopulationExport() ) );

	exportProgramAction = new QAction( "Program...", this );
	exportProgramAction->setToolTip( "Export Program" );
	exportProgramAction->setIconText( "Export Program" );
	exportProgramAction->setShortcut( Qt::CTRL | Qt::ALT | Qt::Key_K );
	QObject::connect( exportProgramAction,
			SIGNAL( triggered() ),
			experimentListView,
			SLOT( slotProgramExport() ) );

	exportIndividualAction = new QAction( "Individual...", this );
	exportIndividualAction->setToolTip( "Export Individual" );
	exportIndividualAction->setIconText( "Export Individual" );
	exportIndividualAction->setShortcut( Qt::CTRL | Qt::ALT | Qt::Key_L );
	QObject::connect( exportIndividualAction,
			SIGNAL( triggered() ),
			experimentListView,
			SLOT( slotIndividualExport() ) );

	exportToGNUPlotAction = new QAction( "gnuplot Data...", this );
	exportToGNUPlotAction->setToolTip( "Export to gnuplot" );
	exportToGNUPlotAction->setIconText( "Export to gnuplot" );
	exportToGNUPlotAction->setShortcut( Qt::ALT | Qt::Key_6 );
	QObject::connect( exportToGNUPlotAction,
			SIGNAL( triggered() ),
			experimentListView,
			SLOT( slotGNUPlotExport() ) );

	QIcon icon_quitProgramAction( QPixmap( sigelRoot + "/pixmaps/quitApplicationSmall.xpm" ) );
	icon_quitProgramAction.addPixmap( QPixmap( sigelRoot + "/pixmaps/quitApplicationLarge.xpm" ) );
	quitProgramAction = new QAction( icon_quitProgramAction, "&Quit", this );
	quitProgramAction->setToolTip( "Quit" );
	quitProgramAction->setIconText( "Quit" );
	quitProgramAction->setShortcut( Qt::CTRL | Qt::Key_Q );
	QObject::connect( quitProgramAction,
			SIGNAL( triggered() ),
			this,
			SLOT( slotAboutToQuit() ) );
	quitProgramAction->setStatusTip( "Quits the application." );

	// create the view actions
	QIcon icon_viewPopulationAction( QPixmap( sigelRoot + "/pixmaps/individualSmall.xpm" ) );
	icon_viewPopulationAction.addPixmap( QPixmap( sigelRoot + "/pixmaps/individualLarge.xpm" ) );
	viewPopulationAction = new QAction( icon_viewPopulationAction, "&Population", this );
	viewPopulationAction->setToolTip( "Population" );
	viewPopulationAction->setIconText( "Population" );
	viewPopulationAction->setShortcut( Qt::ALT | Qt::Key_P );
	QObject::connect( viewPopulationAction,
			SIGNAL( triggered() ),
			experimentListView,
			SLOT( slotShowIndividuals() ) );
	viewPopulationAction->setStatusTip( "Shows the population." );

	QIcon icon_viewRobotAction( QPixmap( sigelRoot + "/pixmaps/robotSmall.xpm" ) );
	icon_viewRobotAction.addPixmap( QPixmap( sigelRoot + "/pixmaps/robotLarge.xpm" ) );
	viewRobotAction = new QAction( icon_viewRobotAction, "&Robot", this );
	viewRobotAction->setToolTip( "Robot" );
	viewRobotAction->setIconText( "Robot" );
	viewRobotAction->setShortcut( Qt::ALT | Qt::Key_R );
	QObject::connect( viewRobotAction,
			SIGNAL( triggered() ),
			experimentListView,
			SLOT( slotShowRobot() ) );
	viewRobotAction->setStatusTip( "Shows the robot." );

	QIcon icon_viewLanguageParametersAction( QPixmap( sigelRoot + "/pixmaps/balloonSmall.xpm" ) );
	icon_viewLanguageParametersAction.addPixmap( QPixmap( sigelRoot + "/pixmaps/balloonLarge.xpm" ) );
	viewLanguageParametersAction = new QAction( icon_viewLanguageParametersAction, "&Language Parameters", this );
	viewLanguageParametersAction->setToolTip( "Language" );
	viewLanguageParametersAction->setIconText( "Language" );
	viewLanguageParametersAction->setShortcut( Qt::ALT | Qt::Key_L );
	QObject::connect( viewLanguageParametersAction,
			SIGNAL( triggered() ),
			experimentListView,
			SLOT( slotShowLanguageParameters() ) );
	viewLanguageParametersAction->setStatusTip( "Shows the language parameters." );

	QIcon icon_viewGPParametersAction( QPixmap( sigelRoot + "/pixmaps/dnaSmall.xpm" ) );
	icon_viewGPParametersAction.addPixmap( QPixmap( sigelRoot + "/pixmaps/dnaLarge.xpm" ) );
	viewGPParametersAction = new QAction( icon_viewGPParametersAction, "&GP Parameters", this );
	viewGPParametersAction->setToolTip( "Genetic" );
	viewGPParametersAction->setIconText( "Genetic" );
	viewGPParametersAction->setShortcut( Qt::ALT | Qt::Key_G );
	QObject::connect( viewGPParametersAction,
			SIGNAL( triggered() ),
			experimentListView,
			SLOT( slotShowGPParameters() ) );
	viewGPParametersAction->setStatusTip( "Shows the genetic programming parameters." );

	QIcon icon_viewSimulationParametersAction( QPixmap( sigelRoot + "/pixmaps/simulationParameterSmall.xpm" ) );
	icon_viewSimulationParametersAction.addPixmap( QPixmap( sigelRoot + "/pixmaps/simulationParameterLarge.xpm" ) );
	viewSimulationParametersAction = new QAction( icon_viewSimulationParametersAction, "&Simulation Parameters", this );
	viewSimulationParametersAction->setToolTip( "Simulation" );
	viewSimulationParametersAction->setIconText( "Simulation" );
	viewSimulationParametersAction->setShortcut( Qt::ALT | Qt::Key_S );
	QObject::connect( viewSimulationParametersAction,
			SIGNAL( triggered() ),
			experimentListView,
			SLOT( slotShowSimulationParameters() ) );
	viewSimulationParametersAction->setStatusTip( "Shows the simulation parameters." );

	QIcon icon_viewEnvironmentAction( QPixmap( sigelRoot + "/pixmaps/environSmall.xpm" ) );
	icon_viewEnvironmentAction.addPixmap( QPixmap( sigelRoot + "/pixmaps/environLarge.xpm" ) );
	viewEnvironmentAction = new QAction( icon_viewEnvironmentAction, "&Environment", this );
	viewEnvironmentAction->setToolTip( "Environment" );
	viewEnvironmentAction->setIconText( "Environment" );
	viewEnvironmentAction->setShortcut( Qt::ALT | Qt::Key_E );
	QObject::connect( viewEnvironmentAction,
			SIGNAL( triggered() ),
			experimentListView,
			SLOT( slotShowEnvironment() ) );
	viewEnvironmentAction->setStatusTip( "Shows the environment." );

	noExperimentActions.append( renameExperimentAction );
	noExperimentActions.append( deleteExperimentAction );
	noExperimentActions.append( saveExperimentAction );
	noExperimentActions.append( saveExperimentAsAction );
	noExperimentActions.append( cloneExperimentAction );
	noExperimentActions.append( viewGPParametersAction );
	noExperimentActions.append( viewSimulationParametersAction );
	noExperimentActions.append( viewLanguageParametersAction );
	noExperimentActions.append( viewRobotAction );
	noExperimentActions.append( viewEnvironmentAction );
	noExperimentActions.append( viewPopulationAction );

	noExperimentActions.append( importGPParametersAction );
	noExperimentActions.append( importSimulationParametersAction );
	noExperimentActions.append( importRobotAction );
	noExperimentActions.append( importLanguageParametersAction );
	noExperimentActions.append( importPopulationAction );
	noExperimentActions.append( importEnvironmentAction );
	noExperimentActions.append( importProgramAction );
	noExperimentActions.append( importIndividualAction );

	noExperimentActions.append( exportGPParametersAction );
	noExperimentActions.append( exportSimulationParametersAction );
	noExperimentActions.append( exportLanguageParametersAction );
	noExperimentActions.append( exportEnvironmentAction );
	noExperimentActions.append( exportPopulationAction );
	noExperimentActions.append( exportToGNUPlotAction );
	noExperimentActions.append( exportProgramAction );
	noExperimentActions.append( exportIndividualAction );

	QIcon icon_addIndividualsAction( QPixmap( sigelRoot + "/pixmaps/addIndividualsSmall.xpm" ) );
	icon_addIndividualsAction.addPixmap( QPixmap( sigelRoot + "/pixmaps/addIndividualsLarge.xpm" ) );
	addIndividualsAction = new QAction( icon_addIndividualsAction, "&Add...", this );
	addIndividualsAction->setToolTip( "Add" );
	addIndividualsAction->setIconText( "Add" );
	addIndividualsAction->setShortcut( Qt::ALT | Qt::Key_A );
	QObject::connect( addIndividualsAction,
			SIGNAL( triggered() ),
			experimentListView,
			SLOT( slotAddIndividuals() ) );
	addIndividualsAction->setStatusTip( "Adds individuals to the current experiment." );

	QIcon icon_deleteIndividualsAction( QPixmap( sigelRoot + "/pixmaps/deleteIndividualsSmall.xpm" ) );
	icon_deleteIndividualsAction.addPixmap( QPixmap( sigelRoot + "/pixmaps/deleteIndividualsLarge.xpm" ) );
	deleteIndividualsAction = new QAction( icon_deleteIndividualsAction, "&Delete", this );
	deleteIndividualsAction->setToolTip( "Delete" );
	deleteIndividualsAction->setIconText( "Delete" );
	deleteIndividualsAction->setShortcut( Qt::ALT | Qt::Key_D );
	QObject::connect( deleteIndividualsAction,
			SIGNAL( triggered() ),
			experimentListView,
			SLOT( slotDeleteIndividuals() ) );
	deleteIndividualsAction->setStatusTip( "Deletes the selected individuals from the currently selected experiment." );

	resetAllFitnessValuesAction = new QAction( "Reset All Fitness Values", this );
	resetAllFitnessValuesAction->setToolTip( "Reset All Fitness Values" );
	resetAllFitnessValuesAction->setIconText( "Reset All Fitness Values" );
	resetAllFitnessValuesAction->setShortcut( Qt::ALT | Qt::Key_O );
	QObject::connect( resetAllFitnessValuesAction,
			SIGNAL( triggered() ),
			experimentListView,
			SLOT( slotResetAllFitnessValues() ) );
	resetAllFitnessValuesAction->setStatusTip( "Clears the fitness of every individual." );

	QIcon icon_visualizeIndividualsAction( QPixmap( sigelRoot + "/pixmaps/visualizeSmall.xpm" ) );
	icon_visualizeIndividualsAction.addPixmap( QPixmap( sigelRoot + "/pixmaps/visualizeLarge.xpm" ) );
	visualizeIndividualsAction = new QAction( icon_visualizeIndividualsAction, "&Visualize", this );
	visualizeIndividualsAction->setToolTip( "Visualize" );
	visualizeIndividualsAction->setIconText( "Visualize" );
	visualizeIndividualsAction->setShortcut( Qt::ALT | Qt::Key_V );
	QObject::connect( visualizeIndividualsAction,
			SIGNAL( triggered() ),
			experimentListView,
			SLOT( slotVisualizeIndividuals() ) );
	visualizeIndividualsAction->setStatusTip( "Visualizes the selected individuals." );

	noExperimentActions.append( addIndividualsAction );
	noExperimentActions.append( deleteIndividualsAction );
	noExperimentActions.append( resetAllFitnessValuesAction );
	noExperimentActions.append( visualizeIndividualsAction );

	slotEnableNoExperimentActions( false );

	// New and Open are locked during a run.
	evolutionRunningActions.append( newExperimentAction );
	evolutionRunningActions.append( openExperimentAction );
	evolutionRunningActions.append( renameExperimentAction );
	evolutionRunningActions.append( deleteExperimentAction );
	evolutionRunningActions.append( saveExperimentAction );
	evolutionRunningActions.append( saveExperimentAsAction );
	evolutionRunningActions.append( cloneExperimentAction );
	evolutionRunningActions.append( quitProgramAction );

	evolutionRunningActions.append( importGPParametersAction );
	evolutionRunningActions.append( importSimulationParametersAction );
	evolutionRunningActions.append( importRobotAction );
	evolutionRunningActions.append( importLanguageParametersAction );
	evolutionRunningActions.append( importPopulationAction );
	evolutionRunningActions.append( importEnvironmentAction );
	evolutionRunningActions.append( importProgramAction );
	evolutionRunningActions.append( importIndividualAction );

	evolutionRunningActions.append( exportGPParametersAction );
	evolutionRunningActions.append( exportSimulationParametersAction );
	evolutionRunningActions.append( exportLanguageParametersAction );
	evolutionRunningActions.append( exportEnvironmentAction );
	evolutionRunningActions.append( exportPopulationAction );
	evolutionRunningActions.append( exportToGNUPlotAction );
	evolutionRunningActions.append( exportProgramAction );
	evolutionRunningActions.append( exportIndividualAction );

	evolutionRunningActions.append( addIndividualsAction );
	evolutionRunningActions.append( deleteIndividualsAction );
	evolutionRunningActions.append( resetAllFitnessValuesAction );
	evolutionRunningActions.append( visualizeIndividualsAction );

	// use MetaGP button
	QIcon icon_mtUseAction( QPixmap( sigelRoot + "/pixmaps/mt_UseSmall.xpm" ) );
	icon_mtUseAction.addPixmap( QPixmap( sigelRoot + "/pixmaps/mt_UseSmall.xpm" ) );
	mtUseAction = new QAction( icon_mtUseAction, "&Use MetaGP", this );
	mtUseAction->setToolTip( "Meta" );
	mtUseAction->setIconText( "Meta" );
	mtUseAction->setCheckable( true );
	mtUseAction->setStatusTip( "Activates the use of the MetaGP system to speed up the evolution." );
	mtUseAction->setEnabled( false );
	QObject::connect( mtUseAction, SIGNAL( toggled( bool ) ), SLOT( slotMTUseMT( bool ) ) );

	// configure MetaGP-System button
	QIcon icon_mtConfigureAction( QPixmap( sigelRoot + "/pixmaps/mt_ConfSmall.xpm" ) );
	icon_mtConfigureAction.addPixmap( QPixmap( sigelRoot + "/pixmaps/mt_ConfSmall.xpm" ) );
	mtConfigureAction = new QAction( icon_mtConfigureAction, "&Configure System...", this );
	mtConfigureAction->setToolTip( "Configure Meta" );
	mtConfigureAction->setIconText( "Configure Meta" );
	mtConfigureAction->setStatusTip( "Opens the configuration dialog of the MetaGP system." );
	mtConfigureAction->setEnabled( false );
	QObject::connect( mtConfigureAction, SIGNAL( triggered() ), SLOT( slotMTConfigureSystem() ) );

	// MetaGP system selection (evaluator or classifier)
	mtChoiceTypeActionGroup = new QActionGroup( this );
	mtChoiceTypeActionGroup->setObjectName( "mtChoiceTypeActionGroup" );
	mtChoiceTypeActionGroup->setExclusive( true );
	mtChoiceEvaluatorAction = new QAction( "&Evaluator System", mtChoiceTypeActionGroup );
	mtChoiceEvaluatorAction->setToolTip( "Choose evaluator system" );
	mtChoiceEvaluatorAction->setIconText( "Choose evaluator system" );
	mtChoiceEvaluatorAction->setCheckable( true );
	mtChoiceEvaluatorAction->setChecked( true );
	mtSelectedSystem = mtChoiceEvaluatorAction;
	mtChoiceEvaluatorAction->setStatusTip( "Chooses the Evaluator System. Replaces the simulation-based fitness calculation by a MetaGP system which needs fewer simulations." );

	mtChoiceClassifierAction = new QAction( "Cl&assifier System", mtChoiceTypeActionGroup );
	mtChoiceClassifierAction->setToolTip( "Choose classifier system" );
	mtChoiceClassifierAction->setIconText( "Choose classifier system" );
	mtChoiceClassifierAction->setCheckable( true );
	mtChoiceClassifierAction->setStatusTip( "Chooses the Classifier System. Replaces the fitness-based tournament decision by a MetaGP system which needs fewer fitness calculations." );

	mtChoiceTypeActionGroup->setEnabled( false );
	QObject::connect( mtChoiceTypeActionGroup, SIGNAL( triggered( QAction * ) ), SLOT( slotMTSwitchSystem( QAction * ) ) );

	noExperimentActions.append( mtUseAction );

	// The four MetaGP actions change MetaGP state, which is a run
	// parameter, so all four are locked during a run.
	evolutionRunningActions.append( mtUseAction );
	evolutionRunningActions.append( mtConfigureAction );
	evolutionRunningActions.append( mtChoiceEvaluatorAction );
	evolutionRunningActions.append( mtChoiceClassifierAction );
}

void SIG_MainWindow::createMenus()
{
	// create the file menu
	fileMenu = new QMenu( this );
	fileMenu->addAction( newExperimentAction );
	experimentListView->experimentListViewMenu->addAction( newExperimentAction );
	fileMenu->addAction( cloneExperimentAction );
	experimentListView->experimentListViewMenu->addAction( cloneExperimentAction );
	fileMenu->addAction( renameExperimentAction );
	fileMenu->addAction( deleteExperimentAction );
	experimentListView->experimentListViewMenu->addAction( deleteExperimentAction );

	fileMenu->addSeparator();
	experimentListView->experimentListViewMenu->addSeparator();

	fileMenu->addAction( openExperimentAction );
	experimentListView->experimentListViewMenu->addAction( openExperimentAction );
	fileMenu->addAction( saveExperimentAction );
	experimentListView->experimentListViewMenu->addAction( saveExperimentAction );
	fileMenu->addAction( saveExperimentAsAction );
	experimentListView->experimentListViewMenu->addAction( saveExperimentAsAction );

	fileMenu->addSeparator();

	// create the import menu
	QMenu *importMenu = new QMenu( this );
	importMenu->setObjectName( "importMenu" );
	importMenu->addAction( importGPParametersAction );
	importMenu->addAction( importSimulationParametersAction );
	importMenu->addAction( importLanguageParametersAction );
	importMenu->addAction( importEnvironmentAction );
	importMenu->addAction( importPopulationAction );
	importMenu->addAction( importRobotAction );

	importMenu->addSeparator();

	importMenu->addAction( importProgramAction );
	importMenu->addAction( importIndividualAction );

	importMenu->setTitle( "Import" );
	fileMenu->addMenu( importMenu );

	// create the export menu
	QMenu *exportMenu = new QMenu( this );
	exportMenu->setObjectName( "exportMenu" );
	exportMenu->addAction( exportGPParametersAction );
	exportMenu->addAction( exportSimulationParametersAction );
	exportMenu->addAction( exportLanguageParametersAction );
	exportMenu->addAction( exportEnvironmentAction );
	exportMenu->addAction( exportPopulationAction );

	exportMenu->addSeparator();

	exportMenu->addAction( exportProgramAction );
	exportMenu->addAction( exportIndividualAction );

	exportMenu->addSeparator();

	exportMenu->addAction( exportToGNUPlotAction );

	exportMenu->setTitle( "Export" );
	fileMenu->addMenu( exportMenu );

	fileMenu->addSeparator();

	fileMenu->addAction( quitProgramAction );

	// create the view menu
	viewMenu = new QMenu( this );
	viewMenu->setObjectName( "viewMenu" );
	viewMenu->addAction( viewPopulationAction );
	viewMenu->addAction( viewRobotAction );
	viewMenu->addAction( viewLanguageParametersAction );
	viewMenu->addAction( viewGPParametersAction );
	viewMenu->addAction( viewSimulationParametersAction );
	viewMenu->addAction( viewEnvironmentAction );

	optionsMenu = new QMenu( this );
	optionsMenu->setObjectName( "optionsMenu" );
	bigPixmapAction = optionsMenu->addAction( "Use Big Pixmaps", this, SLOT( slotUseBigPixmaps() ) );
	bigPixmapAction->setCheckable( true );
	textLabelsAction = optionsMenu->addAction( "Use Text Labels", this, SLOT( slotUseTextLabels() ) );
	textLabelsAction->setCheckable( true );

	optionsMenu->addSeparator();

	optionsMenu->addAction( "Change Font...", this, SLOT( slotChangeFont() ) );

	// create the help menu
	helpMenu = new QMenu( this );
	helpMenu->setObjectName( "helpMenu" );
	helpMenu->addAction( "About", this, SLOT( slotAbout() ) );

	// create the action menu
	individualsMenu = new QMenu( this );
	individualsMenu->setObjectName( "individualsMenu" );
	individualsMenu->addAction( addIndividualsAction );
	individualsMenu->addAction( deleteIndividualsAction );
	individualsMenu->addAction( resetAllFitnessValuesAction );

	individualsMenu->addSeparator();

	individualsMenu->addAction( visualizeIndividualsAction );

	// create the Meta-GP menu
	mtMenu = new QMenu( this );
	mtMenu->setObjectName( "mtMenu" );
	mtMenu->addAction( mtUseAction );
	mtMenu->addAction( mtConfigureAction );

	// MetaGP system selection (evaluator or classifier)
	mtMenu->addSeparator();
	mtMenu->addActions( mtChoiceTypeActionGroup->actions() );

	fileMenu->setTitle( "&File" );
	menuBar()->addMenu( fileMenu );
	viewMenu->setTitle( "&View" );
	menuBar()->addMenu( viewMenu );
	individualsMenu->setTitle( "&Individuals" );
	menuBar()->addMenu( individualsMenu );
	optionsMenu->setTitle( "&Options" );
	menuBar()->addMenu( optionsMenu );
	mtMenu->setTitle( "&MetaGP" );
	menuBar()->addMenu( mtMenu ); // insert the MetaGP menu
	helpMenu->setTitle( "&Help" );
	menuBar()->addMenu( helpMenu );
}

void SIG_MainWindow::createToolBars()
{
	fileToolBar = addToolBar( "File" );
	fileToolBar->setObjectName( "fileToolbar" );

	fileToolBar->addAction( newExperimentAction );
	fileToolBar->addAction( deleteExperimentAction );
	fileToolBar->addSeparator();
	fileToolBar->addAction( openExperimentAction );
	fileToolBar->addAction( saveExperimentAction );
	fileToolBar->addSeparator();
	fileToolBar->addAction( quitProgramAction );

	viewToolBar = addToolBar( "View" );
	viewToolBar->setObjectName( "viewToolBar" );

	viewToolBar->addAction( viewPopulationAction );
	viewToolBar->addAction( viewRobotAction );
	viewToolBar->addAction( viewLanguageParametersAction );
	viewToolBar->addAction( viewGPParametersAction );
	viewToolBar->addAction( viewSimulationParametersAction );
	viewToolBar->addAction( viewEnvironmentAction );

	individualsToolBar = addToolBar( "Individuals" );
	individualsToolBar->setObjectName( "individualsToolBar" );

	individualsToolBar->addAction( addIndividualsAction );
	individualsToolBar->addAction( deleteIndividualsAction );
	individualsToolBar->addSeparator();
	individualsToolBar->addAction( visualizeIndividualsAction );

	mtToolBar = addToolBar( QString() );
	mtToolBar->setObjectName( "mtToolbar" );

	mtToolBar->addAction( mtUseAction );
	mtToolBar->addAction( mtConfigureAction );
}

void SIG_MainWindow::createWidgets( const QString &sigelRoot )
{
	splitter = new QSplitter( this );
	splitter->setObjectName( "Splitter" );
	splitter->setFrameStyle( QFrame::Box | QFrame::Sunken );

	setCentralWidget( splitter );

	widgetStack = new QStackedWidget( splitter );
	widgetStack->setObjectName( "WidgetStack" );
	widgetStack->setContentsMargins( 6, 6, 6, 6 );
	widgetStack->setFrameStyle( QFrame::Box | QFrame::Sunken );

	experimentListView = new SIGEL_MasterGUI::SIG_ExperimentListView( splitter, widgetStack );

	splitter->insertWidget( 0, experimentListView );
	splitter->setOpaqueResize();

	// Real pixel widths. Numbers far below the splitter's width are ignored and
	// the surplus goes by size policy instead, which hands most of it to the tree.
	QList<int> valList;
	valList += 280;
	valList += 1000;
	splitter->setSizes( valList );
	splitter->setStretchFactor( 0, 0 );
	splitter->setStretchFactor( 1, 1 );

	splitter->setContentsMargins( 6, 6, 6, 6 );

	widgetBase = new QLabel( this );
	widgetBase->setObjectName( "baseWidget" );
	widgetBase->setPixmap( QPixmap( sigelRoot + "/pixmaps/noExperiment.png" ) );

	// The image is square. Scaling it to the widget stretches it.
	widgetBase->setAlignment( Qt::AlignCenter );
	widgetStack->addWidget( widgetBase );
	widgetStack->setCurrentWidget( widgetBase );
}

void SIG_MainWindow::slotAbout()
{
	SIG_InfoBox theInfoBox( this, true );
	theInfoBox.resize( 600, -1 );
	theInfoBox.exec();
}

void SIG_MainWindow::slotShowEmpty( bool isNotEmpty )
{
	if( !isNotEmpty )
	{
		widgetStack->setCurrentWidget( widgetBase );
	}
}

bool SIG_MainWindow::askBeforeQuitting()
{
	return QMessageBox::warning( this, "Quit SIGEL",
			"Do you really want to quit?\nThere may be unsaved experiments.",
			QMessageBox::Yes | QMessageBox::No, QMessageBox::Yes ) == QMessageBox::Yes;
}

void SIG_MainWindow::slotAboutToQuit()
{
	// closeEvent asks the user. Asking here and then calling quit() would ask
	// twice, because quit() closes every window.
	close();
}

void SIG_MainWindow::slotUseBigPixmaps()
{
	// 25 is the largest Small pixmap, 48 the largest Large one -- both measured
	// from the .xpm files, not assumed uniform.
	bool usesBigPixmaps = iconSize().width() < 48;
	bigPixmapAction->setChecked( usesBigPixmaps );
	setIconSize( usesBigPixmaps ? QSize( 48, 48 ) : QSize( 25, 25 ) );
}

void SIG_MainWindow::slotUseTextLabels()
{
	bool usesTextLabels = toolButtonStyle() != Qt::ToolButtonTextUnderIcon;
	textLabelsAction->setChecked( usesTextLabels );
	setToolButtonStyle( usesTextLabels ? Qt::ToolButtonTextUnderIcon
			: Qt::ToolButtonIconOnly );
}

void SIG_MainWindow::slotChangeFont()
{
	bool ok;
	QFont newFont = QFontDialog::getFont( &ok, QApplication::font(), this );
	if( ok )
	{
		qApp->setFont( newFont );
	}
}

// MetaGP slots

// actual experiment should use the metaGP system
// set the corresponding flag in actual experiment
// make the experiment create the metaGP-System
void SIG_MainWindow::slotMTUseMT( bool state )
{
	// toggled() also fires on setChecked(), which slotCurrentExperimentChanged calls during a run too.
	if( experimentListView->isRunning() )
	{
		return;
	}

	SIG_GUIGPExperiment *currentExperiment = experimentListView->currentlySelectedExperiment();
	if( currentExperiment && currentExperiment->gpExperiment.mtController->useMeta( state ) )
	{
		mtConfigureAction->setEnabled( state );
		mtChoiceTypeActionGroup->setEnabled( state );
		if( state )
		{
			showMetaGPKind();
		}
	}
}

// show the configuration window for the metaGP-System used by the actual experiment
void SIG_MainWindow::slotMTConfigureSystem()
{
	// Refuse during a run, as well as greying the menu.
	if( experimentListView->isRunning() )
	{
		return;
	}

	SIG_GUIGPExperiment *currentExperiment = experimentListView->currentlySelectedExperiment();
	if( currentExperiment )
	{
		currentExperiment->gpExperiment.mtController->configureSystem( this );
	}
}

// switch the actual experiment to the other metaGP system
void SIG_MainWindow::slotMTSwitchSystem( QAction *selSystem )
{
	// Refuse during a run, as well as greying the group.
	if( experimentListView->isRunning() )
	{
		return;
	}

	// triggered() also fires when the user clicks the system that is already
	// selected. Nothing changes then.
	if( selSystem == mtSelectedSystem )
	{
		return;
	}

	SIG_GUIGPExperiment *currentExperiment = experimentListView->currentlySelectedExperiment();
	if( currentExperiment )
	{
		if( mtChoiceClassifierAction->isChecked() )
		{
			if( !currentExperiment->gpExperiment.mtController->switchSystem( MT_SubstituteKind::Classifier ) )
			{
				mtChoiceEvaluatorAction->setChecked( true );
			}
		}
		else
		{
			if( !currentExperiment->gpExperiment.mtController->switchSystem( MT_SubstituteKind::Evaluator ) )
			{
				mtChoiceClassifierAction->setChecked( true );
			}
		}
	}

	// switchSystem() may refuse and roll the choice back above,
	// so this records what is actually checked.
	mtSelectedSystem = mtChoiceClassifierAction->isChecked()
			? mtChoiceClassifierAction : mtChoiceEvaluatorAction;
}

void SIG_MainWindow::slotCurrentExperimentChanged()
{
	SIG_GUIGPExperiment *currentExperiment = experimentListView->currentlySelectedExperiment();
	if( !currentExperiment )
	{
		return;
	}

	if( !currentExperiment->gpExperiment.mtController->IsEnabled() )
	{
		// no meta gp-system is used
		mtChoiceTypeActionGroup->setEnabled( false );
		mtConfigureAction->setEnabled( false );
		mtUseAction->setChecked( false );
		return;
	}

	// currently selected experiment use meta gp-system
	//
	// NOT while a run is going. This slot fires one line after the tree-click emit that
	// APPLIES the run lock (SIG_ExperimentListView::slotSelectionChanged), so without this
	// check it would hand these two straight back.
	if( !experimentListView->isRunning() )
	{
		mtChoiceTypeActionGroup->setEnabled( true );
		mtConfigureAction->setEnabled( true );
	}

	mtUseAction->setChecked( true );
	showMetaGPKind();
}

void SIG_MainWindow::showMetaGPKind()
{
	SIG_GUIGPExperiment *currentExperiment = experimentListView->currentlySelectedExperiment();
	if( !currentExperiment )
	{
		return;
	}

	if( currentExperiment->gpExperiment.mtController->UsedSystem() == MT_SubstituteKind::Evaluator )
	{
		mtSelectedSystem = mtChoiceEvaluatorAction;
	}
	else
	{
		mtSelectedSystem = mtChoiceClassifierAction;
	}

	mtSelectedSystem->setChecked( true );
}

void SIG_MainWindow::slotEnableNoExperimentActions( bool enable )
{
	for( QAction *a : noExperimentActions )
	{
		a->setEnabled( enable );
	}

	// Most of these actions are also in evolutionRunningActions. During a run, re-apply the lock
	// after this loop rather than filtering the list, so the two lists cannot drift apart.
	if( enable && experimentListView->isRunning() )
	{
		slotEnableEvolutionRunningActions( false );
	}
}

void SIG_MainWindow::slotEnableEvolutionRunningActions( bool enable )
{
	for( QAction *a : evolutionRunningActions )
	{
		a->setEnabled( enable );
	}
}

void SIG_MainWindow::closeEvent( QCloseEvent *event )
{
	QMainWindow::closeEvent( event );
	if( !event->isAccepted() )
	{
		return;
	}

	// Quit is greyed during a run; the window's close button cannot be.
	if( experimentListView->isRunning() )
	{
		event->ignore();
		return;
	}

	// File > Quit closes the window too, so this is the only place that asks.
	if( askBeforeQuitting() )
	{
		qApp->quit();
	}
	else
	{
		event->ignore();
	}
}

}
