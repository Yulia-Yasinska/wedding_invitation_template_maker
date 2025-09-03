#pragma once
using namespace System;
using namespace System::IO;
using namespace System::Windows::Forms;
using namespace System::ComponentModel;
using namespace System::Collections::Generic;
using namespace System::Web::Script::Serialization;   // JavaScriptSerializer

ref class JsonStorage
{
private:
    static String^ filePath = "data.json";

public:
    /// <summary>Зберігає словник у JSON‑файл. Якщо файл існує – перепитує.</summary>
    static void Save(Dictionary<String^, Object^>^ dict)
    {
        JavaScriptSerializer^ serializer = gcnew JavaScriptSerializer();
        String^ json = serializer->Serialize(dict);

        if (File::Exists(filePath))
        {
            System::Windows::Forms::DialogResult res =
                MessageBox::Show("Файл уже існує. Перезаписати?",
                    "Підтвердження", MessageBoxButtons::YesNo,
                    MessageBoxIcon::Question);
            if (res != DialogResult::Yes) return;
        }

        File::WriteAllText(filePath, json);
        MessageBox::Show("Дані успішно збережено!",
            "OK", MessageBoxButtons::OK, MessageBoxIcon::Information);
    }

    /// <summary>Повертає словник з файлу або порожній, якщо файлу немає/помилка.</summary>
    static Dictionary<String^, Object^>^ Load()
    {
        Dictionary<String^, Object^>^ dict = gcnew Dictionary<String^, Object^>();
        try
        {
            if (!File::Exists(filePath)) return dict;
            String^ json = File::ReadAllText(filePath);
            JavaScriptSerializer^ s = gcnew JavaScriptSerializer();
            dict = safe_cast<Dictionary<String^, Object^>^>(s->DeserializeObject(json));
        }
        catch (Exception^) { /* ігноруємо – повернемо пустий */ }
        return dict;
    }
};

