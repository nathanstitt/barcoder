/////////////////////////////////////////////////////////////////////////////
// Name:        textdlgg.cpp
// Purpose:     item_dialog
// Author:      Julian Smart
// Modified by:
// Created:     04/01/98
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart and Markus Holzem
// Licence:     wxWindows license
/////////////////////////////////////////////////////////////////////////////

// ============================================================================
// declarations
// ============================================================================

// ----------------------------------------------------------------------------
// headers
// ----------------------------------------------------------------------------

#ifdef __GNUG__
    #pragma implementation "textdlgg.h"
#endif

// For compilers that support precompilation, includes "wx.h".
#include "wx/wxprec.h"

#ifdef __BORLANDC__
    #pragma hdrstop
#endif

#if wxUSE_TEXTDLG

#ifndef WX_PRECOMP
    #include "wx/utils.h"
    #include "wx/dialog.h"
    #include "wx/button.h"
    #include "wx/stattext.h"
    #include "wx/textctrl.h"
    #include "wx/intl.h"
    #include "wx/sizer.h"
#endif

#if wxUSE_STATLINE
    #include "wx/statline.h"
#endif

#include "item_dialog.h"
#include <iostream>

// ----------------------------------------------------------------------------
// constants
// ----------------------------------------------------------------------------

static const int wxID_TEXT = 3000;

// ============================================================================
// implementation
// ============================================================================

// ----------------------------------------------------------------------------
// item_dialog
// ----------------------------------------------------------------------------

BEGIN_EVENT_TABLE(item_dialog, wxDialog)
    EVT_BUTTON(wxID_OK, item_dialog::OnOK)
END_EVENT_TABLE()

IMPLEMENT_CLASS(item_dialog, wxDialog)

item_dialog::item_dialog(wxWindow *parent,
                                     const wxString& message,
                                     const wxString& caption,
                                     const wxString& value,
                                     long style,
                                     const wxPoint& pos)
                 : wxDialog(parent, -1, caption, pos, wxDefaultSize,
                            wxDEFAULT_DIALOG_STYLE | wxDIALOG_MODAL),
                   m_value(value)
{
    m_dialogStyle = style;


    wxBeginBusyCursor();

    wxBoxSizer *topsizer = new wxBoxSizer( wxVERTICAL );

    // 1) text message
    topsizer->Add( CreateTextSizer( message ), 0, wxALL, 10 );

    // 2) text ctrl
    m_textctrl = new wxTextCtrl(this, wxID_TEXT, "",
                                wxDefaultPosition, wxSize(300, -1),
                                style & ~item_dialogStyle);

    topsizer->Add( m_textctrl, 1, wxEXPAND | wxLEFT|wxRIGHT, 15 );




    // 3) static line
    topsizer->Add( new wxStaticLine( this, -1 ), 0, wxEXPAND | wxLEFT|wxRIGHT|wxTOP, 10 );


    // 4) buttons
    topsizer->Add( CreateButtonSizer( style ), 0, wxCENTRE | wxALL, 10 );

    SetAutoLayout( TRUE );
    SetSizer( topsizer );

    topsizer->SetSizeHints( this );
    topsizer->Fit( this );

    Centre( wxBOTH );

    SetFocus();

    m_textctrl->SetFocus();
    m_textctrl->SetValue( m_value );
    //m_textctrl->SetInsertionPointEnd();
    m_textctrl->SetSelection( -1,-1 );
    
    wxEndBusyCursor();

}

void item_dialog::OnOK(wxCommandEvent& WXUNUSED(event) )
{
	m_value = m_textctrl->GetValue();
	EndModal(wxID_OK);

}

void item_dialog::SetValue(const wxString& val)
{
	m_value = val;
        m_textctrl->SetValue(val);
	m_textctrl->SetInsertionPointEnd();
}



wxString
item_dialog::GetValue() const {
	return m_textctrl->GetValue();
}
#endif // wxUSE_TEXTDLG
