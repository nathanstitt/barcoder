/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "labels_panel.h"
#include "labels_frame.h"
#include "item_dialog.h"

#include <stdio.h>
#include <fcntl.h>
#include <wx/spinctrl.h>
#include <fstream>
#include <iostream>

struct text_ctrl : public wxTextCtrl {
	text_ctrl( labels_panel *parent, long style=wxTE_PROCESS_ENTER ) : 
		wxTextCtrl( parent ,-1,"",wxDefaultPosition,wxDefaultSize,style   ),
		parent_(parent)
	{ }

	void on_key( wxKeyEvent& event ) {
		if (  event.KeyCode()  == WXK_RETURN  ) {
			parent_->print();
		} else if ( event.KeyCode() == WXK_ESCAPE ){
			parent_->parent_->Destroy();
		} else {
			event.Skip();
		}
	}

	void on_focus( const wxFocusEvent& ){
		SetSelection(-1,-1);
	}

	void off_focus( const wxFocusEvent& ){
		SetSelection(0,0);
	}
	labels_panel *parent_;
	DECLARE_EVENT_TABLE();
};

BEGIN_EVENT_TABLE( text_ctrl, wxTextCtrl )
	EVT_CHAR( text_ctrl::on_key )
	EVT_SET_FOCUS( text_ctrl::on_focus )
	EVT_KILL_FOCUS( text_ctrl::off_focus )
END_EVENT_TABLE()

struct qty_ctrl : public wxTextCtrl {
	qty_ctrl( labels_panel *parent ) :
		wxTextCtrl( parent,-1,"",wxDefaultPosition,wxDefaultSize,wxTE_PROCESS_ENTER, wxTextValidator( wxFILTER_NUMERIC ) ),
		parent_(parent)
	{

	}

	void on_key( wxKeyEvent& event ) {
		if (  event.KeyCode()  == WXK_RETURN  ) {
			parent_->print();
		} else if ( event.KeyCode() == WXK_ESCAPE ){
			parent_->parent_->Destroy();
		} else {
			event.Skip();
		}
	}
	void reset(){
		SetValue("1");
		SetFocus();
		SetSelection(-1,-1);
	}

	int get(){
		long ret=1;
		GetValue().ToLong( &ret );
		return ret;
	}
	labels_panel *parent_;
	DECLARE_EVENT_TABLE();
};

BEGIN_EVENT_TABLE( qty_ctrl, wxTextCtrl )
	EVT_CHAR( qty_ctrl::on_key )
END_EVENT_TABLE()


labels_panel::labels_panel( labels_frame *parent ) :
	wxPanel(parent,-1),
	parent_ (parent)
{
	wxLayoutConstraints *c;


	c = new wxLayoutConstraints;
	c->top.SameAs(this, wxTop,10 );
	c->left.SameAs(this,wxLeft, 20 );
	c->width.AsIs();
	c->height.AsIs();
	wxStaticText *label = new wxStaticText(this, -1, "Qty");
	label->SetConstraints(c);

	qty_ = new qty_ctrl(this);
	c = new wxLayoutConstraints;
	c->top.SameAs( label, wxBottom,5 );
	c->left.SameAs( this,wxLeft, 20 );
	c->right.PercentOf( this,wxWidth,25 );
	c->height.AsIs();
	qty_->SetConstraints(c);

	c = new wxLayoutConstraints;
	c->top.SameAs(this, wxTop,10 );
	c->left.SameAs(qty_,wxRight, 10 );
	c->width.AsIs();
	c->height.AsIs();
	label = new wxStaticText(this, -1, "Item #");
	label->SetConstraints(c);


	item_ = new text_ctrl(this,wxTE_READONLY|wxTE_PROCESS_ENTER);
	c = new wxLayoutConstraints;
	c->top.SameAs( label, wxBottom,5 );
	c->left.SameAs( qty_,wxRight, 10 );
	c->right.PercentOf( this,wxWidth,48 );
	c->height.AsIs();
	item_->SetConstraints(c);


	c = new wxLayoutConstraints;
	c->top.SameAs(this,wxTop,10 );
	c->left.PercentOf( this,wxWidth,52 );
	c->width.AsIs();
	c->height.AsIs();
	label = new wxStaticText(this, -1, "Price");
	label->SetConstraints(c);

	price_ = new text_ctrl(this);
	c = new wxLayoutConstraints;
	c->top.SameAs( label, wxBottom,5 );
	c->left.PercentOf( this,wxWidth,52 );
	c->right.SameAs(this,wxRight, 20 );
	c->height.AsIs();
	price_->SetConstraints(c);


 	c = new wxLayoutConstraints;
	c->top.SameAs(item_, wxBottom,10 );
	c->left.SameAs(this,wxLeft, 20 );
	c->width.AsIs();
	c->height.AsIs();
	label = new wxStaticText(this, -1, "Description");
	label->SetConstraints(c);

	descrip_ = new text_ctrl(this);
	c = new wxLayoutConstraints;
	c->top.SameAs( label, wxBottom,5 );
	c->left.SameAs( this,wxLeft, 20 );
	c->right.SameAs(this,wxRight, 20 );
	c->height.AsIs();
	descrip_->SetConstraints(c);

	
	c = new wxLayoutConstraints;
	c->top.SameAs(descrip_, wxBottom,20 );
	c->centreX.SameAs(this,wxCentreX);
	c->width.AsIs();
	c->height.AsIs();
	print_btn_ = new wxButton(this,PRINT_BTN,"Print");
	print_btn_->SetConstraints(c);


	this->SetAutoLayout( TRUE );

	this->get_item();
}


void
labels_panel::print(){
	std::ofstream prn("/dev/lp0", std::ios::out);

	if ( ! prn.is_open() ){ // assume we are on win32
		prn.close();
		prn.open("LPT1", std::ios::out);
		if ( ! prn.is_open() ){ 
			wxMessageBox("Failed to open printer port", "Error", wxICON_HAND | wxOK );
			return;
		}
	}

// 	wxString price = price_->GetValue();
// 	wxString descrip = descrip_->GetValue();
// 	descrip.Replace( "\"","\\\"", true );
// 	wxString line1,line2;

	
// 	if ( descrip.Len() > 40 ) {
// 		unsigned int break_pt=40;
// 		while ( break_pt && descrip[break_pt] != ' ' ){
// 			--break_pt;
// 		}
		
// 		if ( ! break_pt )
// 			break_pt = 40;

// 		line1 = descrip.Mid(0, break_pt );
// 		line2 = descrip.Mid(break_pt+1, descrip.Len() );
// 	}
// 	for ( int count=0; ( ! prn.bad() ) && ( count < qty_->get() ) ; ++count ){
// 		prn << "\n"
// 		    << "OD\n"
// 		    << "N\n"
// 		    << "S1\n"
// 		    << "ZB\n"
// 		    << "Q406,24\n"
// 		    << "q609\n"
// 		    << "X7,7,5,600,385\n"
// 		    << "A20,20,0,3,1,1,N,\"      AllMed 816-350-2113 allmed.net\"\n"
// 		    << "A20,65,0,5,1,2,N,\"" << price.Prepend("$ ").Pad( ( 12 - price.Len()  ) , ' ', false ) << "\"\n";
// 		if ( line2.empty() ){
// 			prn << "A20,205,0,3,1,1,N,\"" << descrip << "\"\n";
// 		} else {
// 			prn << "A20,190,0,3,1,1,N,\"" << line1 <<  "\"\n";
// 			prn << "A20,220,0,3,1,1,N,\"" << line2 <<  "\"\n";
// 		}
// 		prn << "B50,250,0,3,2,6,100,B,\"" << item_->GetValue() << "\"\n"
// 		    << "P1\n";
// 	}

	if ( prn.bad() ){
		wxMessageBox("Failed write to printer port", "Error", wxICON_HAND | wxOK ); 
	}
	prn.close();
	
	this->get_item();
}

void
labels_panel::get_item(){

	item_dialog dlg(this,"Enter Item Number", "Item Number?", last_code_ );
	if ( dlg.ShowModal() == wxID_OK ){
		last_code_= dlg.GetValue();
		item itm = item::find( last_code_ );
 		if ( itm.ok() ){
 			item_->SetValue( itm.code );
 			descrip_->SetValue( itm.descrip );
 			price_->SetValue( itm.price );
 		}
	}

	qty_->reset();
// 	last_code_ = wxGetTextFromUser("Enter Item Number", "Item Number?", last_code_, this );
// 	if ( ! last_code_.empty() ){
// 		item itm = item::find( last_code_ );
// 		if ( itm.ok() ){
// 			item_->SetValue( itm.code );
// 			descrip_->SetValue( itm.descrip );
// 			price_->SetValue( itm.price );
// 		}
// 	}
}

BEGIN_EVENT_TABLE(labels_panel, wxPanel)
	EVT_BUTTON(PRINT_BTN, labels_panel::print )
END_EVENT_TABLE()
