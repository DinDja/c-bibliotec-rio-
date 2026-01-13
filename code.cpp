#include <wx/wx.h>
#include <wx/listctrl.h>
#include <wx/file.h>
#include <wx/statline.h>
#include <wx/srchctrl.h>
#include <wx/graphics.h>
#include <wx/textfile.h>
#include <wx/tokenzr.h>
#include <vector>
#include <fstream>
#include <sstream>
#include <algorithm>

#pragma comment(lib, "wxmsw33u_core.lib")
#pragma comment(lib, "wxbase33u.lib")
#pragma comment(lib, "tiff.lib")
#pragma comment(lib, "jpeg.lib")
#pragma comment(lib, "libpng16.lib")
#pragma comment(lib, "zlib.lib")
#pragma comment(lib, "pcre2-8.lib")
#pragma comment(lib, "libexpat.lib")
#pragma comment(lib, "kernel32.lib")
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "comdlg32.lib")
#pragma comment(lib, "winspool.lib")
#pragma comment(lib, "winmm.lib")
#pragma comment(lib, "shell32.lib")
#pragma comment(lib, "comctl32.lib")
#pragma comment(lib, "ole32.lib")
#pragma comment(lib, "oleaut32.lib")
#pragma comment(lib, "uuid.lib")
#pragma comment(lib, "rpcrt4.lib")
#pragma comment(lib, "advapi32.lib")
#pragma comment(lib, "wsock32.lib")
#pragma comment(lib, "wininet.lib")

struct Livro {
    int id;
    wxString titulo;
    wxString autor;
    wxString categoria;
    int paginas;
    int progresso;
    bool emprestado;
    wxString locatario;
};

class ModernCard : public wxPanel {
public:
    ModernCard(wxWindow* parent, const wxString& label, const wxString& value, const wxColour& accent)
        : wxPanel(parent, wxID_ANY, wxDefaultPosition, wxSize(200, 100)) {
        SetBackgroundColour(wxColour(30, 41, 59));
        
        wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);
        
        wxStaticText* lbl = new wxStaticText(this, wxID_ANY, label);
        lbl->SetForegroundColour(wxColour(148, 163, 184));
        lbl->SetFont(wxFont(10, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
        
        valText = new wxStaticText(this, wxID_ANY, value);
        valText->SetForegroundColour(accent);
        valText->SetFont(wxFont(22, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
        
        sizer->Add(lbl, 0, wxALL, 10);
        sizer->Add(valText, 0, wxLEFT | wxBOTTOM, 10);
        
        SetSizer(sizer);
    }

    void SetValue(const wxString& val) { valText->SetLabel(val); }

private:
    wxStaticText* valText;
};

class ArsenalFrame : public wxFrame {
public:
    ArsenalFrame() : wxFrame(nullptr, wxID_ANY, wxString::FromUTF8("ARSENAL LITERÁRIO 2026"), wxDefaultPosition, wxSize(1200, 850)) {
        SetIcon(wxICON(app_icon));
        SetBackgroundColour(wxColour(15, 23, 42));

        carregar_dados();

        wxPanel* root = new wxPanel(this);
        wxBoxSizer* mainSizer = new wxBoxSizer(wxHORIZONTAL);

        wxPanel* sidebar = new wxPanel(root, wxID_ANY, wxDefaultPosition, wxSize(260, -1));
        sidebar->SetBackgroundColour(wxColour(30, 41, 59));
        wxBoxSizer* sidebarSizer = new wxBoxSizer(wxVERTICAL);

        wxStaticText* logo = new wxStaticText(sidebar, wxID_ANY, "ARSENAL");
        logo->SetForegroundColour(wxColour(59, 130, 246));
        logo->SetFont(wxFont(24, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
        sidebarSizer->Add(logo, 0, wxALL | wxALIGN_CENTER, 30);

        auto addButton = [&](int id, const wxString& label) {
            wxButton* b = new wxButton(sidebar, id, label, wxDefaultPosition, wxSize(-1, 45));
            b->SetBackgroundColour(wxColour(51, 65, 85));
            b->SetForegroundColour(*wxWHITE);
            sidebarSizer->Add(b, 0, wxALL | wxEXPAND, 10);
        };

        addButton(1001, wxString::FromUTF8("INVENTÁRIO"));
        addButton(1002, "INCORPORAR");
        addButton(1003, wxString::FromUTF8("RELATÓRIO"));
        
        sidebarSizer->AddStretchSpacer();
        
        lblStatus = new wxStaticText(sidebar, wxID_ANY, "SISTEMA OPERACIONAL");
        lblStatus->SetForegroundColour(wxColour(52, 211, 153));
        sidebarSizer->Add(lblStatus, 0, wxALL | wxALIGN_CENTER, 20);

        sidebar->SetSizer(sidebarSizer);

        wxPanel* content = new wxPanel(root);
        wxBoxSizer* contentSizer = new wxBoxSizer(wxVERTICAL);

        wxPanel* dashboard = new wxPanel(content);
        wxBoxSizer* dashSizer = new wxBoxSizer(wxHORIZONTAL);
        
        cardTotal = new ModernCard(dashboard, "TOTAL NO ACERVO", "0", wxColour(241, 245, 249));
        cardLidos = new ModernCard(dashboard, "OBRAS CONCLUÍDAS", "0", wxColour(52, 211, 153));
        cardEmprestados = new ModernCard(dashboard, "EM MISSÃO", "0", wxColour(251, 191, 36));

        dashSizer->Add(cardTotal, 1, wxEXPAND | wxALL, 10);
        dashSizer->Add(cardLidos, 1, wxEXPAND | wxALL, 10);
        dashSizer->Add(cardEmprestados, 1, wxEXPAND | wxALL, 10);
        dashboard->SetSizer(dashSizer);

        contentSizer->Add(dashboard, 0, wxEXPAND | wxTOP, 10);

        wxPanel* controlBar = new wxPanel(content);
        wxBoxSizer* controlSizer = new wxBoxSizer(wxHORIZONTAL);

        searchCtrl = new wxSearchCtrl(controlBar, 2001, wxEmptyString, wxDefaultPosition, wxSize(400, 35));
        searchCtrl->SetDescriptiveText(wxString::FromUTF8("Rastrear por título ou autor..."));
        controlSizer->Add(searchCtrl, 0, wxALL | wxALIGN_CENTER_VERTICAL, 15);

        wxArrayString cats;
        cats.Add("Todas Categorias");
        cats.Add(wxString::FromUTF8("Ficção"));
        cats.Add(wxString::FromUTF8("Não-Ficção"));
        cats.Add(wxString::FromUTF8("Técnico"));
        cats.Add("Biografia");
        
        filterCombo = new wxComboBox(controlBar, 2002, "Todas Categorias", wxDefaultPosition, wxSize(200, 35), cats, wxCB_READONLY);
        controlSizer->Add(filterCombo, 0, wxALL | wxALIGN_CENTER_VERTICAL, 15);

        controlBar->SetSizer(controlSizer);
        contentSizer->Add(controlBar, 0, wxEXPAND);

        listaAcervo = new wxListCtrl(content, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxLC_REPORT | wxLC_SINGLE_SEL);
        listaAcervo->SetBackgroundColour(wxColour(30, 41, 59));
        listaAcervo->SetForegroundColour(wxColour(241, 245, 249));
        listaAcervo->SetFont(wxFont(11, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL));
        
        listaAcervo->InsertColumn(0, "ID", wxLIST_FORMAT_LEFT, 60);
        listaAcervo->InsertColumn(1, wxString::FromUTF8("OBRA / AUTOR"), wxLIST_FORMAT_LEFT, 450);
        listaAcervo->InsertColumn(2, "CATEGORIA", wxLIST_FORMAT_LEFT, 150);
        listaAcervo->InsertColumn(3, "PROGRESSO", wxLIST_FORMAT_LEFT, 120);
        listaAcervo->InsertColumn(4, wxString::FromUTF8("LOGÍSTICA"), wxLIST_FORMAT_LEFT, 200);

        contentSizer->Add(listaAcervo, 1, wxEXPAND | wxALL, 15);

        wxBoxSizer* actionSizer = new wxBoxSizer(wxHORIZONTAL);
        auto addAction = [&](int id, const wxString& label, const wxColour& bg) {
            wxButton* b = new wxButton(content, id, label, wxDefaultPosition, wxSize(150, 40));
            b->SetBackgroundColour(bg);
            b->SetForegroundColour(*wxWHITE);
            actionSizer->Add(b, 0, wxRIGHT, 15);
        };

        addAction(1004, "ATUALIZAR", wxColour(59, 130, 246));
        addAction(1005, wxString::FromUTF8("EMPRÉSTIMO"), wxColour(30, 41, 59));
        addAction(1006, "REMOVER", wxColour(239, 68, 68));

        contentSizer->Add(actionSizer, 0, wxLEFT | wxBOTTOM, 20);

        content->SetSizer(contentSizer);

        mainSizer->Add(sidebar, 0, wxEXPAND);
        mainSizer->Add(content, 1, wxEXPAND);

        root->SetSizer(mainSizer);

        atualizar_lista();

        Bind(wxEVT_BUTTON, &ArsenalFrame::on_adicionar, this, 1002);
        Bind(wxEVT_BUTTON, &ArsenalFrame::on_progresso, this, 1004);
        Bind(wxEVT_BUTTON, &ArsenalFrame::on_emprestimo, this, 1005);
        Bind(wxEVT_BUTTON, &ArsenalFrame::on_remover, this, 1006);
        Bind(wxEVT_BUTTON, &ArsenalFrame::on_stats, this, 1003);
        Bind(wxEVT_TEXT, &ArsenalFrame::on_search, this, 2001);
        Bind(wxEVT_COMBOBOX, &ArsenalFrame::on_filter, this, 2002);
    }

private:
    std::vector<Livro> acervo;
    wxListCtrl* listaAcervo;
    wxSearchCtrl* searchCtrl;
    wxComboBox* filterCombo;
    wxStaticText* lblStatus;
    ModernCard *cardTotal, *cardLidos, *cardEmprestados;

    void carregar_dados() {
        wxTextFile file;
        if (!file.Open("arsenal_data.csv")) return;

        acervo.clear();
        for (wxString line = file.GetFirstLine(); !file.Eof(); line = file.GetNextLine()) {
            if (line.IsEmpty()) continue;
            wxStringTokenizer tk(line, "|");
            if (tk.CountTokens() < 8) continue;

            Livro l;
            l.id = wxAtoi(tk.GetNextToken());
            l.titulo = tk.GetNextToken();
            l.autor = tk.GetNextToken();
            l.categoria = tk.GetNextToken();
            l.paginas = wxAtoi(tk.GetNextToken());
            l.progresso = wxAtoi(tk.GetNextToken());
            l.emprestado = tk.GetNextToken() == "1";
            l.locatario = tk.GetNextToken();
            acervo.push_back(l);
        }
        file.Close();
    }

    void salvar_dados() {
        wxTextFile file;
        if (!wxFileExists("arsenal_data.csv")) {
            file.Create("arsenal_data.csv");
        } else {
            file.Open("arsenal_data.csv");
            file.Clear();
        }

        for (const auto& l : acervo) {
            wxString line = wxString::Format("%d|%s|%s|%s|%d|%d|%d|%s",
                l.id, l.titulo, l.autor, l.categoria, l.paginas, l.progresso,
                l.emprestado ? 1 : 0, l.locatario);
            file.AddLine(line);
        }
        file.Write();
        file.Close();
    }

    void atualizar_lista(wxString query = "", wxString cat = "Todas Categorias") {
        listaAcervo->DeleteAllItems();
        int lidosCount = 0;
        int emprestadosCount = 0;

        for (const auto& l : acervo) {
            bool matchesQuery = query.IsEmpty() || l.titulo.Lower().Contains(query.Lower()) || l.autor.Lower().Contains(query.Lower());
            bool matchesCat = cat == "Todas Categorias" || l.categoria == cat;

            if (matchesQuery && matchesCat) {
                long idx = listaAcervo->InsertItem(listaAcervo->GetItemCount(), wxString::Format("%d", l.id));
                listaAcervo->SetItem(idx, 1, l.titulo + " [" + l.autor + "]");
                listaAcervo->SetItem(idx, 2, l.categoria);
                
                double ratio = (l.paginas > 0) ? (double)l.progresso / l.paginas : 0;
                listaAcervo->SetItem(idx, 3, wxString::Format("%.0f%%", ratio * 100));
                
                wxString loc = l.emprestado ? wxString::FromUTF8("MISSÃO: ") + l.locatario : wxString::FromUTF8("DISPONÍVEL");
                listaAcervo->SetItem(idx, 4, loc);

                if (ratio >= 1.0) lidosCount++;
                if (l.emprestado) {
                    emprestadosCount++;
                    listaAcervo->SetItemTextColour(idx, wxColour(251, 191, 36));
                } else if (ratio >= 1.0) {
                    listaAcervo->SetItemTextColour(idx, wxColour(52, 211, 153));
                }
            }
        }
        
        cardTotal->SetValue(wxString::Format("%zu", acervo.size()));
        cardLidos->SetValue(wxString::Format("%d", lidosCount));
        cardEmprestados->SetValue(wxString::Format("%d", emprestadosCount));
    }

    void on_adicionar(wxCommandEvent& event) {
        wxTextEntryDialog dlgT(this, wxString::FromUTF8("Título da Obra:"), "Incorporação");
        if (dlgT.ShowModal() != wxID_OK) return;
        wxTextEntryDialog dlgA(this, "Autor:", "Incorporação");
        if (dlgA.ShowModal() != wxID_OK) return;
        
        wxArrayString choices;
        choices.Add(wxString::FromUTF8("Ficção"));
        choices.Add(wxString::FromUTF8("Não-Ficção"));
        choices.Add(wxString::FromUTF8("Técnico"));
        choices.Add("Biografia");
        wxSingleChoiceDialog dlgC(this, "Categoria Táctica:", "Incorporação", choices);
        if (dlgC.ShowModal() != wxID_OK) return;

        wxTextEntryDialog dlgP(this, wxString::FromUTF8("Total de Páginas:"), "Incorporação");
        if (dlgP.ShowModal() != wxID_OK) return;

        Livro l;
        l.id = acervo.empty() ? 101 : acervo.back().id + 1;
        l.titulo = dlgT.GetValue();
        l.autor = dlgA.GetValue();
        l.categoria = dlgC.GetStringSelection();
        l.paginas = wxAtoi(dlgP.GetValue());
        l.progresso = 0;
        l.emprestado = false;
        l.locatario = "N/A";
        
        acervo.push_back(l);
        salvar_dados();
        atualizar_lista();
    }

    void on_progresso(wxCommandEvent& event) {
        long sel = listaAcervo->GetNextItem(-1, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED);
        if (sel == -1) return;
        int id = wxAtoi(listaAcervo->GetItemText(sel, 0));
        
        for (auto& l : acervo) {
            if (l.id == id) {
                wxTextEntryDialog dlg(this, "Paginas absorvidas:", "Logística", wxString::Format("%d", l.progresso));
                if (dlg.ShowModal() == wxID_OK) {
                    l.progresso = std::min(wxAtoi(dlg.GetValue()), l.paginas);
                    salvar_dados();
                    atualizar_lista(searchCtrl->GetValue(), filterCombo->GetStringSelection());
                }
                break;
            }
        }
    }

    void on_emprestimo(wxCommandEvent& event) {
        long sel = listaAcervo->GetNextItem(-1, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED);
        if (sel == -1) return;
        int id = wxAtoi(listaAcervo->GetItemText(sel, 0));
        
        for (auto& l : acervo) {
            if (l.id == id) {
                if (l.emprestado) {
                    l.emprestado = false;
                    l.locatario = "N/A";
                } else {
                    wxTextEntryDialog dlg(this, "Identificar Destinatário:", "Empréstimo");
                    if (dlg.ShowModal() == wxID_OK) {
                        l.emprestado = true;
                        l.locatario = dlg.GetValue();
                    }
                }
                salvar_dados();
                atualizar_lista(searchCtrl->GetValue(), filterCombo->GetStringSelection());
                break;
            }
        }
    }

    void on_remover(wxCommandEvent& event) {
        long sel = listaAcervo->GetNextItem(-1, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED);
        if (sel == -1) return;
        if (wxMessageBox(wxString::FromUTF8("Confirmar remoção definitiva dos registos?"), "Aviso Crítico", wxYES_NO | wxICON_WARNING) == wxYES) {
            int id = wxAtoi(listaAcervo->GetItemText(sel, 0));
            acervo.erase(std::remove_if(acervo.begin(), acervo.end(), [id](const Livro& b){ return b.id == id; }), acervo.end());
            salvar_dados();
            atualizar_lista();
        }
    }

    void on_stats(wxCommandEvent& event) {
        int total = acervo.size();
        int lidos = 0;
        long pagTotal = 0;
        for (const auto& l : acervo) {
            if (l.progresso >= l.paginas && l.paginas > 0) lidos++;
            pagTotal += l.progresso;
        }
        wxMessageBox(wxString::Format(wxString::FromUTF8("Obras: %d\nConcluídas: %d\nTotal de Páginas: %ld"), total, lidos, pagTotal), "Relatório Táctico");
    }

    void on_search(wxCommandEvent& event) {
        atualizar_lista(event.GetString(), filterCombo->GetStringSelection());
    }

    void on_filter(wxCommandEvent& event) {
        atualizar_lista(searchCtrl->GetValue(), event.GetString());
    }
};

class ArsenalApp : public wxApp {
public:
    virtual bool OnInit() {
        ArsenalFrame* frame = new ArsenalFrame();
        frame->Show(true);
        return true;
    }
};

wxIMPLEMENT_APP(ArsenalApp);