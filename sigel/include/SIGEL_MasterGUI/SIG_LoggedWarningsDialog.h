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
#ifndef SIGEL_MASTERGUI_SIG_LOGGEDWARNINGSDIALOG_H
#define SIGEL_MASTERGUI_SIG_LOGGEDWARNINGSDIALOG_H

#include <qmessagebox.h>

namespace SIGEL_MasterGUI
{

/**
 * Shows the warnings that SIGEL logs. It opens with the first warning, does not block the window
 * behind it, and counts the warnings until it is closed. All messages still go to stderr.
 */
class SIG_LoggedWarningsDialog : public QMessageBox
{
public:

	/** Installs the message handler; one dialog at a time. */
	SIG_LoggedWarningsDialog( QWidget *parent );

	/** Puts the previous message handler back. */
	~SIG_LoggedWarningsDialog() override;

private:

	/**
	 * Passes every message on to the previous handler. Warnings of the SIGEL categories also go to
	 * the dialog, queued, because the meta-GP thread logs too.
	 */
	static void messageHandler( QtMsgType type, const QMessageLogContext &context, const QString &message );

	/** Adds one warning line and shows the dialog. */
	void showWarning( const QString &line );

	/** The dialog that shows the warnings, and the handler that was installed before. */
	static SIG_LoggedWarningsDialog *instance;
	static QtMessageHandler previousHandler;

	/** The number of warnings since the dialog was last opened. */
	int warningCount;
};

}

#endif // SIGEL_MASTERGUI_SIG_LOGGEDWARNINGSDIALOG_H
