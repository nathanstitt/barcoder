/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Alliance Medical. Created by Nathan Stitt  
 */

#ifndef _LABELS_FRAME_H_
#define _LABELS_FRAME_H_

#include "wx/wx.h"
#include "wx/frame.h"


class labels_panel;

// Define a new frame type: this is going to be our main frame
class labels_frame : public wxFrame {
public:
	// ctor(s)
	labels_frame();
	void on_quit(wxCommandEvent& event); 
	void on_print(wxCommandEvent& event); 
	void on_close(wxCloseEvent& event);
private:

	labels_panel *panel_;
	enum {
		Inv_File_Quit,
		Inv_File_Print,

	};
	// any class wishing to process wxWindows events must use this macro
	DECLARE_EVENT_TABLE();
};





#endif // _LABELS_FRAME_H_
