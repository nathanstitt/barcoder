/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */



#include "labels_frame.h"
#include "labels_panel.h"
#include "cash_register_icon.xpm"


labels_frame::labels_frame() :
	wxFrame( 0, -1, "Barcode Details", wxDefaultPosition, wxSize(450, 250) )
{
	this->SetIcon(wxIcon(cash_register_icon_xpm));
	// create a menu bar
        wxMenu *menu_file = new wxMenu;
        menu_file->Append( Inv_File_Print, "&Lookup\tCtrl-L","Lookup Item");
        menu_file->Append( Inv_File_Quit, "E&xit\tAlt-X", "Exit Screen");

        // now append the freshly created menu to the menu bar...
        wxMenuBar *menu_bar = new wxMenuBar;
        menu_bar->Append(menu_file, "&File");

        // ... and attach this menu bar to the frame
        this->SetMenuBar(menu_bar);

	panel_=new labels_panel( this );
	panel_->SetFocus();
}

void 
labels_frame::on_quit(wxCommandEvent& WXUNUSED(event)) {
	this->Destroy();
}


void
labels_frame::on_print(wxCommandEvent& WXUNUSED(event)) {
	panel_->get_item();
}

void
labels_frame::on_close(wxCloseEvent& event) {
	this->Destroy();
}

BEGIN_EVENT_TABLE(labels_frame, wxFrame )
	EVT_MENU( Inv_File_Quit,  labels_frame::on_quit )
        EVT_MENU( Inv_File_Print, labels_frame::on_print )
	EVT_CLOSE( labels_frame::on_close )
END_EVENT_TABLE()
