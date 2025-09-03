#pragma once
#include "JsonStorage.h"

namespace Template_maker {

    // Клас форми для введення даних про весілля
    public ref class WeddingForm : public System::Windows::Forms::Form
    {
    public:
        // Конструктор форми
        WeddingForm()
        {
            InitializeComponent(); // Створення елементів інтерфейсу
            auto d = JsonStorage::Load(); // Завантаження попередньо збережених даних
            if (d->Count) FillFromDict(d);  // Якщо є дані — заповнюємо поля
        }

    protected:
        // Деструктор — звільняє ресурси
        ~WeddingForm() { if (components) delete components; }

    private:
        // Оголошення всіх полів форми
        System::Windows::Forms::TextBox^ brideBox;
        System::Windows::Forms::TextBox^ groomBox;
        System::Windows::Forms::DateTimePicker^ datePicker;
        System::Windows::Forms::TextBox^ ceremonyLocationBox;
        System::Windows::Forms::TextBox^ ceremonyTimeBox;
        System::Windows::Forms::TextBox^ banquetLocationBox;
        System::Windows::Forms::TextBox^ banquetTimeBox;
        System::Windows::Forms::PictureBox^ imageBox;
        System::Windows::Forms::Button^ chooseImgBtn;
        System::Windows::Forms::OpenFileDialog^ openFileDialog;
        System::Windows::Forms::Button^ saveBtn;

        System::ComponentModel::Container^ components;
        System::String^ currentImagePath;

#pragma region Windows Form Designer generated code

        // Метод створює всі елементи інтерфейсу
        void InitializeComponent(void)
        {
            // Встановлюємо розмір та заголовок вікна
            this->Width = 750;
            this->Height = 700;
            this->Text = "Wedding shablonizer";

            // Додаємо мітку та текстове поле для нареченої
            auto brideLbl = gcnew Label();
            brideLbl->Text = "Ім'я нареченої:"; brideLbl->Top = 20; brideLbl->Left = 20;
            this->Controls->Add(brideLbl);
            brideBox = gcnew TextBox(); brideBox->Top = 20; brideBox->Left = 250; brideBox->Width = 250;
            this->Controls->Add(brideBox);

            // Так само для інших пунктів
            auto groomLbl = gcnew Label();
            groomLbl->Text = "Ім'я нареченого:"; groomLbl->Top = 60; groomLbl->Left = 20;
            this->Controls->Add(groomLbl);
            groomBox = gcnew TextBox(); groomBox->Top = 60; groomBox->Left = 250; groomBox->Width = 250;
            this->Controls->Add(groomBox);

            auto dateLbl = gcnew Label();
            dateLbl->Text = "Дата весілля:"; dateLbl->Top = 100; dateLbl->Left = 20;
            this->Controls->Add(dateLbl);
            datePicker = gcnew DateTimePicker(); datePicker->Top = 100; datePicker->Left = 250;
            this->Controls->Add(datePicker);

            auto cerLocLbl = gcnew Label();
            cerLocLbl->Text = "Місце проведення церемонії:"; cerLocLbl->Top = 140; cerLocLbl->Left = 20; cerLocLbl->Width = 220;
            this->Controls->Add(cerLocLbl);
            ceremonyLocationBox = gcnew TextBox(); ceremonyLocationBox->Top = 140; ceremonyLocationBox->Left = 250; ceremonyLocationBox->Width = 250;
            this->Controls->Add(ceremonyLocationBox);

            auto cerTimeLbl = gcnew Label();
            cerTimeLbl->Text = "Час проведення церемонії:"; cerTimeLbl->Top = 180; cerTimeLbl->Left = 20; cerTimeLbl->Width = 220;
            this->Controls->Add(cerTimeLbl);
            ceremonyTimeBox = gcnew TextBox(); ceremonyTimeBox->Top = 180; ceremonyTimeBox->Left = 250; ceremonyTimeBox->Width = 250;
            this->Controls->Add(ceremonyTimeBox);

            auto banLocLbl = gcnew Label();
            banLocLbl->Text = "Місце проведення бенкету:"; banLocLbl->Top = 220; banLocLbl->Left = 20; banLocLbl->Width = 220;
            this->Controls->Add(banLocLbl);
            banquetLocationBox = gcnew TextBox(); banquetLocationBox->Top = 220; banquetLocationBox->Left = 250; banquetLocationBox->Width = 250;
            this->Controls->Add(banquetLocationBox);

            auto banTimeLbl = gcnew Label();
            banTimeLbl->Text = "Час проведення бенкету:"; banTimeLbl->Top = 260; banTimeLbl->Left = 20; banTimeLbl->Width = 220;
            this->Controls->Add(banTimeLbl);
            banquetTimeBox = gcnew TextBox(); banquetTimeBox->Top = 260; banquetTimeBox->Left = 250; banquetTimeBox->Width = 250;
            this->Controls->Add(banquetTimeBox);

            auto imgLbl = gcnew Label();
            imgLbl->Text = "Зображення молодих (jpg):"; imgLbl->Top = 300; imgLbl->Left = 20; imgLbl->Width = 220;
            this->Controls->Add(imgLbl);
            imageBox = gcnew PictureBox();
            imageBox->Top = 330; imageBox->Left = 250; imageBox->Width = 150; imageBox->Height = 150;
            imageBox->SizeMode = PictureBoxSizeMode::StretchImage;
            imageBox->BorderStyle = BorderStyle::FixedSingle;
            this->Controls->Add(imageBox);

            chooseImgBtn = gcnew Button();
            chooseImgBtn->Text = "Обрати фото..."; chooseImgBtn->Top = 490; chooseImgBtn->Left = 250; chooseImgBtn->Width = 100;
            chooseImgBtn->Click += gcnew EventHandler(this, &WeddingForm::ChooseImage);
            this->Controls->Add(chooseImgBtn);

            // Налаштування діалогу відкриття зображення
            openFileDialog = gcnew OpenFileDialog();
            openFileDialog->Filter = "Image Files|*.jpg;*.jpeg;*.png;*.bmp";

            saveBtn = gcnew Button();
            saveBtn->Text = "Зберегти"; saveBtn->Top = 530; saveBtn->Left = 250;
            saveBtn->Click += gcnew EventHandler(this, &WeddingForm::OnSave);
            this->Controls->Add(saveBtn);
        }
#pragma endregion

        // Обробка кнопки "Обрати фото..."
        void ChooseImage(Object^ sender, EventArgs^ e)
        {
            if (openFileDialog->ShowDialog() == System::Windows::Forms::DialogResult::OK)
            {
                currentImagePath = openFileDialog->FileName; // Запам’ятовуємо вибраний файл
                LoadImageToBox(currentImagePath);  // Завантажуємо в PictureBox
            }
        }

        // Завантаження зображення з файлу в PictureBox
        void LoadImageToBox(String^ path)
        {

            // Якщо раніше було зображення — видаляємо (звільняємо ресурс)
            if (imageBox->Image != nullptr)
            {
                delete imageBox->Image;
                imageBox->Image = nullptr;
            }

            imageBox->Image = System::Drawing::Image::FromFile(path); // Нове зображення
        }


        // Обробка кнопки "Зберегти"
        void OnSave(Object^ sender, EventArgs^ e)
        {
            auto d = gcnew System::Collections::Generic::Dictionary<System::String^, System::Object^>();

            // Зберігаємо значення з полів у словник
            d["bride"] = brideBox->Text;
            d["groom"] = groomBox->Text;
            d["date"] = datePicker->Value.ToShortDateString();
            d["ceremonyLocation"] = ceremonyLocationBox->Text;
            d["ceremonyTime"] = ceremonyTimeBox->Text;
            d["banquetLocation"] = banquetLocationBox->Text;
            d["banquetTime"] = banquetTimeBox->Text;

            // Шлях до папки зображень і до нового файлу
            String^ imagesFolder = "images";
            String^ destPath = System::IO::Path::Combine(imagesFolder, "couple.jpg");

            if (!System::IO::Directory::Exists(imagesFolder))
                System::IO::Directory::CreateDirectory(imagesFolder);

            // Якщо є вибране зображення — копіюємо його
            if (!String::IsNullOrEmpty(currentImagePath) && System::IO::File::Exists(currentImagePath))
            {
                try
                {
                    if (System::IO::File::Exists(destPath))
                        System::IO::File::Delete(destPath); // Видаляємо попереднє зображення

                    System::IO::File::Copy(currentImagePath, destPath);   // Копіюємо нове
                    d["image"] = destPath;
                }
                catch (Exception^ ex)
                {
                    d["image"] = currentImagePath;
                }
            }
            else
            {
                d["image"] = currentImagePath; // залишає попереднє значення
            }

            // Зберігаємо все у файл JSON
            JsonStorage::Save(d);
        }

        // Заповнює поля форми із словника, завантаженого з JSON
        void FillFromDict(System::Collections::Generic::Dictionary<System::String^, System::Object^>^ d)
        {
            if (d->ContainsKey("bride"))  brideBox->Text = safe_cast<System::String^>(d["bride"]);
            if (d->ContainsKey("groom"))  groomBox->Text = safe_cast<System::String^>(d["groom"]);
            if (d->ContainsKey("date"))   datePicker->Value = System::DateTime::Parse(safe_cast<System::String^>(d["date"]));
            if (d->ContainsKey("ceremonyLocation")) ceremonyLocationBox->Text = safe_cast<System::String^>(d["ceremonyLocation"]);
            if (d->ContainsKey("ceremonyTime"))     ceremonyTimeBox->Text = safe_cast<System::String^>(d["ceremonyTime"]);
            if (d->ContainsKey("banquetLocation"))  banquetLocationBox->Text = safe_cast<System::String^>(d["banquetLocation"]);
            if (d->ContainsKey("banquetTime"))      banquetTimeBox->Text = safe_cast<System::String^>(d["banquetTime"]);
            if (d->ContainsKey("image"))
            {
                currentImagePath = safe_cast<System::String^>(d["image"]);
                if (!String::IsNullOrEmpty(currentImagePath) && System::IO::File::Exists(currentImagePath))
                {
                    LoadImageToBox(currentImagePath); // Виводимо зображення на форму
                }
            }
        }
    };
}
