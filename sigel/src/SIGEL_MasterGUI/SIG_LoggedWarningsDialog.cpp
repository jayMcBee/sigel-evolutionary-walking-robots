/*
  Copyright 2001 Christian Aue, Abdeladim Benkacem, Jens Busch,
                 Michael Gregorius, Andree Ross, Abdallah Salah Raiyan,
                 Daniel Sawitzki, Volker Strunk, Holger Tuerk,
                 Mihai-Christian Varcol, Jens Ziegler
  Copyright 2026 Jan Barnholt (SIGEL 2.0)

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
#include "SIGEL_MasterGUI/SIG_LoggedWarningsDialog.h"

namespace SIGEL_MasterGUI
{

SIG_LoggedWarningsDialog *SIG_LoggedWarningsDialog::instance = nullptr;
QtMessageHandler SIG_LoggedWarningsDialog::previousHandler = nullptr;

SIG_LoggedWarningsDialog::SIG_LoggedWarningsDialog( QWidget *parent )
	: QMessageBox( QMessageBox::Warning, "SIGEL Warning", "", QMessageBox::Ok, parent ),
	  warningCount( 0 )
{
	// A QMessageBox is application modal; this one must leave the Stop button usable.
	setWindowModality( Qt::NonModal );

	instance = this;
	previousHandler = qInstallMessageHandler( messageHandler );
}

SIG_LoggedWarningsDialog::~SIG_LoggedWarningsDialog()
{
	qInstallMessageHandler( previousHandler );
	instance = nullptr;
}

void SIG_LoggedWarningsDialog::messageHandler( QtMsgType type, const QMessageLogContext &context, const QString &message )
{
	previousHandler( type, context, message );

	// Only SIGEL's categories: a Qt warning raised while the dialog shows would come back here.
	bool sigelCategory = qstrnicmp( context.category, "sigel", 5 ) == 0 || qstrncmp( context.category, "MT_", 3 ) == 0;
	if( type != QtWarningMsg || !sigelCategory )
	{
		return;
	}

	QString line = qFormatLogMessage( type, context, message );
	QMetaObject::invokeMethod( instance, [line]() { instance->showWarning( line ); }, Qt::QueuedConnection );
}

void SIG_LoggedWarningsDialog::showWarning( const QString &line )
{
	if( !isVisible() )
	{
		warningCount = 0;
		setDetailedText( "" );
		show();
	}

	warningCount++;
	setText( QString( "Warnings logged: %1. The details show the first 100, stderr shows all." ).arg( warningCount ) );
	raise();

	// A sensor fault logs on every query; rebuilding an ever longer text would freeze the GUI.
	if( warningCount <= 100 )
	{
		setDetailedText( detailedText() + line + "\n" );
	}
}

}
