#include <wx/wx.h>
#include <wx/listctrl.h>
#include <wx/file.h>
#include <wx/statline.h>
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

struct Livro
{
    int id;
    wxString titulo;
    wxString autor;
    wxString categoria;
    int paginas;
    int progresso;
    bool emprestado;
    wxString locatario;
};

class ArsenalFrame : public wxFrame
{
public:
    ArsenalFrame() : wxFrame(nullptr, wxID_ANY, "ARSENAL LITERÁRIO", wxDefaultPosition, wxSize(1000, 700))
    {
        SetIcon(wxICON(app_icon));

        carregar_dados();

        wxPanel *mainPanel = new wxPanel(this);
        wxBoxSizer *mainSizer = new wxBoxSizer(wxHORIZONTAL);

        wxPanel *sidebar = new wxPanel(mainPanel, wxID_ANY, wxDefaultPosition, wxSize(200, -1));
        sidebar->SetBackgroundColour(wxColour(15, 23, 42));
        wxBoxSizer *sidebarSizer = new wxBoxSizer(wxVERTICAL);

        wxStaticText *logo = new wxStaticText(sidebar, wxID_ANY, "ARSENAL");
        logo->SetForegroundColour(*wxWHITE);
        wxFont logoFont = logo->GetFont();
        logoFont.SetPointSize(18);
        logoFont.SetWeight(wxFONTWEIGHT_BOLD);
        logo->SetFont(logoFont);

        sidebarSizer->Add(logo, 0, wxALL | wxALIGN_CENTER, 20);

        wxButton *btnInv = new wxButton(sidebar, 1001, "INVENTÁRIO");
        wxButton *btnAdd = new wxButton(sidebar, 1002, "INCORPORAR");
        wxButton *btnStats = new wxButton(sidebar, 1003, "RELATÓRIO");

        sidebarSizer->Add(btnInv, 0, wxALL | wxEXPAND, 10);
        sidebarSizer->Add(btnAdd, 0, wxALL | wxEXPAND, 10);
        sidebarSizer->Add(btnStats, 0, wxALL | wxEXPAND, 10);
        sidebarSizer->Add(new wxStaticLine(sidebar), 0, wxEXPAND | wxALL, 10);

        sidebar->SetSizer(sidebarSizer);

        contentPanel = new wxPanel(mainPanel);
        wxBoxSizer *contentSizer = new wxBoxSizer(wxVERTICAL);

        listaAcervo = new wxListCtrl(contentPanel, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxLC_REPORT | wxLC_SINGLE_SEL);
        listaAcervo->InsertColumn(0, "ID", wxLIST_FORMAT_LEFT, 50);
        listaAcervo->InsertColumn(1, "OBRA", wxLIST_FORMAT_LEFT, 250);
        listaAcervo->InsertColumn(2, "AUTOR", wxLIST_FORMAT_LEFT, 150);
        listaAcervo->InsertColumn(3, "PROGRESSO", wxLIST_FORMAT_LEFT, 100);
        listaAcervo->InsertColumn(4, "LOGÍSTICA", wxLIST_FORMAT_LEFT, 200);

        contentSizer->Add(listaAcervo, 1, wxEXPAND | wxALL, 20);

        wxBoxSizer *actionSizer = new wxBoxSizer(wxHORIZONTAL);
        wxButton *btnProg = new wxButton(contentPanel, 1004, "ATUALIZAR");
        wxButton *btnLoan = new wxButton(contentPanel, 1005, "EMPRÉSTIMO");
        wxButton *btnDel = new wxButton(contentPanel, 1006, "REMOVER");

        actionSizer->Add(btnProg, 0, wxRIGHT, 10);
        actionSizer->Add(btnLoan, 0, wxRIGHT, 10);
        actionSizer->Add(btnDel, 0, wxRIGHT, 10);

        contentSizer->Add(actionSizer, 0, wxLEFT | wxBOTTOM, 20);

        contentPanel->SetSizer(contentSizer);

        mainSizer->Add(sidebar, 0, wxEXPAND);
        mainSizer->Add(contentPanel, 1, wxEXPAND);

        mainPanel->SetSizer(mainSizer);

        atualizar_lista();

        Bind(wxEVT_BUTTON, &ArsenalFrame::on_adicionar, this, 1002);
        Bind(wxEVT_BUTTON, &ArsenalFrame::on_progresso, this, 1004);
        Bind(wxEVT_BUTTON, &ArsenalFrame::on_emprestimo, this, 1005);
        Bind(wxEVT_BUTTON, &ArsenalFrame::on_remover, this, 1006);
        Bind(wxEVT_BUTTON, &ArsenalFrame::on_stats, this, 1003);
    }

private:
    std::vector<Livro> acervo;
    wxPanel *contentPanel;
    wxListCtrl *listaAcervo;

    void carregar_dados()
    {
        std::ifstream file("arsenal.csv");
        if (!file.is_open())
            return;
        std::string line;
        while (std::getline(file, line))
        {
            if (line.empty())
                continue;
            std::stringstream ss(line);
            std::string item;
            Livro l;
            try
            {
                std::getline(ss, item, '|');
                l.id = std::stoi(item);
                std::getline(ss, item, '|');
                l.titulo = wxString::FromUTF8(item.c_str());
                std::getline(ss, item, '|');
                l.autor = wxString::FromUTF8(item.c_str());
                std::getline(ss, item, '|');
                l.categoria = wxString::FromUTF8(item.c_str());
                std::getline(ss, item, '|');
                l.paginas = std::stoi(item);
                std::getline(ss, item, '|');
                l.progresso = std::stoi(item);
                std::getline(ss, item, '|');
                l.emprestado = (item == "1");
                std::getline(ss, item, '|');
                l.locatario = wxString::FromUTF8(item.c_str());
                acervo.push_back(l);
            }
            catch (...)
            {
                continue;
            }
        }
        file.close();
    }

    void salvar_dados()
    {
        std::ofstream file("arsenal.csv");
        for (const auto &l : acervo)
        {
            file << l.id << "|" << l.titulo.ToUTF8() << "|" << l.autor.ToUTF8() << "|"
                 << l.categoria.ToUTF8() << "|" << l.paginas << "|" << l.progresso << "|"
                 << (l.emprestado ? "1" : "0") << "|" << l.locatario.ToUTF8() << "\n";
        }
        file.close();
    }

    void atualizar_lista()
    {
        listaAcervo->DeleteAllItems();
        for (const auto &l : acervo)
        {
            long index = listaAcervo->InsertItem(listaAcervo->GetItemCount(), wxString::Format("%d", l.id));
            listaAcervo->SetItem(index, 1, l.titulo);
            listaAcervo->SetItem(index, 2, l.autor);
            double perc = (l.paginas > 0) ? (static_cast<double>(l.progresso) / l.paginas) * 100.0 : 0;
            listaAcervo->SetItem(index, 3, wxString::Format("%.1f%%", perc));
            wxString status = l.emprestado ? "EM MISSÃO: " + l.locatario : "DISPONÍVEL";
            listaAcervo->SetItem(index, 4, status);
        }
    }

    void on_adicionar(wxCommandEvent &event)
    {
        wxTextEntryDialog dlgT(this, "Título:", "Novo Livro");
        if (dlgT.ShowModal() != wxID_OK)
            return;
        wxTextEntryDialog dlgA(this, "Autor:", "Novo Livro");
        if (dlgA.ShowModal() != wxID_OK)
            return;
        wxTextEntryDialog dlgP(this, "Páginas:", "Novo Livro");
        if (dlgP.ShowModal() != wxID_OK)
            return;

        Livro l;
        l.id = acervo.empty() ? 1 : acervo.back().id + 1;
        l.titulo = dlgT.GetValue();
        l.autor = dlgA.GetValue();
        l.categoria = "Geral";
        l.paginas = wxAtoi(dlgP.GetValue());
        l.progresso = 0;
        l.emprestado = false;
        l.locatario = "N/A";

        acervo.push_back(l);
        salvar_dados();
        atualizar_lista();
    }

    void on_progresso(wxCommandEvent &event)
    {
        long sel = listaAcervo->GetNextItem(-1, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED);
        if (sel == -1)
            return;
        wxTextEntryDialog dlg(this, "Páginas lidas:", "Progresso");
        if (dlg.ShowModal() == wxID_OK)
        {
            acervo[sel].progresso = std::min(wxAtoi(dlg.GetValue()), acervo[sel].paginas);
            salvar_dados();
            atualizar_lista();
        }
    }

    void on_emprestimo(wxCommandEvent &event)
    {
        long sel = listaAcervo->GetNextItem(-1, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED);
        if (sel == -1)
            return;
        if (acervo[sel].emprestado)
        {
            acervo[sel].emprestado = false;
            acervo[sel].locatario = "N/A";
        }
        else
        {
            wxTextEntryDialog dlg(this, "Nome do locatário:", "Empréstimo");
            if (dlg.ShowModal() == wxID_OK)
            {
                acervo[sel].emprestado = true;
                acervo[sel].locatario = dlg.GetValue();
            }
        }
        salvar_dados();
        atualizar_lista();
    }

    void on_remover(wxCommandEvent &event)
    {
        long sel = listaAcervo->GetNextItem(-1, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED);
        if (sel == -1)
            return;
        if (wxMessageBox("Remover livro?", "Confirmar", wxYES_NO) == wxYES)
        {
            acervo.erase(acervo.begin() + sel);
            salvar_dados();
            atualizar_lista();
        }
    }

    void on_stats(wxCommandEvent &event)
    {
        int lidos = 0;
        for (const auto &l : acervo)
            if (l.progresso >= l.paginas && l.paginas > 0)
                lidos++;
        wxMessageBox(wxString::Format("Total: %zu\nLidos: %d", acervo.size(), lidos), "Relatório");
    }
};

class ArsenalApp : public wxApp
{
public:
    virtual bool OnInit()
    {
        ArsenalFrame *frame = new ArsenalFrame();
        frame->Show(true);
        return true;
    }
};

wxIMPLEMENT_APP(ArsenalApp);