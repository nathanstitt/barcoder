/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public  
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 *
 * This software is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of   
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * General Public License for more details.
 *
 * You should have received a copy of the GNU General Public
 * License along with this software; if not, write to the Free
 * Software Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
 */

#include "wx/app.h"
#include "wx/frame.h"

#include "wx/stattext.h"
#include "wx/menu.h"
#include "wx/layout.h"
#include "wx/msgdlg.h"
#include "labels_frame.h"
#include "item.h"

#include <iostream>

// ----------------------------------------------------------------------------
// private classes
// ----------------------------------------------------------------------------

// Define a new application type, each program should derive a class from wxApp
class barcoder : public wxApp
{
public:
	virtual int OnExit();
	virtual bool OnInit();
};





// Create a new application object: this macro will allow wxWindows to create
// the application object during program execution (it's better than using a
// static object for many reasons) and also declares the accessor function
// wxGetApp() which will return the reference of the right type (i.e. MyApp and
// not wxApp)
IMPLEMENT_APP(barcoder);

int
barcoder::OnExit(){
	item::shutdown_cache();
	return 0;
}

// `Main program' equivalent: the program execution "starts" here
bool barcoder::OnInit()
{

	std::cout << argc << std::endl;
 	if ( argc > 1 ) {
 		if ( item::initialize_cache( argv[1] ) ){ 
			labels_frame *frame = new labels_frame();
			frame->Show(true);
 		} else {
			return false;
		}
 	} else {
 		wxMessageBox("Usage: barcoder.exe <inventory dbf>", "Error", wxICON_HAND | wxOK );
		return false;
 	}



// 	utils::log_control::initialize_logging( std::cout,LOG_DEBUG );
// 	tmplsql::rdms::connection_string cs;
// 	cs.dbname = "ezpos";
// 	cs.host = "";
// 	tmplsql::rdms::initialize( cs,4 );
// 	tmplsql::handle sql;
// 	std::cout << "Connection status: " << sql.valid() << std::endl;
//         // Create the main application window
//         control_frame *frame = new control_frame();

//         frame->Show(TRUE);

	//	item boo( 2389 );
        // success: wxApp::OnRun() will be called which will enter the main message
        // loop and the application will run. If we returned FALSE here, the
        // application would exit immediately.
        return TRUE;
}
