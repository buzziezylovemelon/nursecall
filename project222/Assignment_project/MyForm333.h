#pragma once

// ส่วนหัวสำหรับใช้งาน Internet และจัดการข้อความ
using namespace System;
using namespace System::ComponentModel;
using namespace System::Collections;
using namespace System::Windows::Forms;
using namespace System::Data;
using namespace System::Drawing;
using namespace System::Net; // สำหรับส่งข้อมูลผ่านเน็ต
using namespace System::Text; // สำหรับจัดการตัวหนังสือ

namespace Assignment_project {

	public ref class MyForm333 : public System::Windows::Forms::Form
	{
	public:
		MyForm333(void)
		{
			InitializeComponent();
		}

	protected:
		~MyForm333()
		{
			if (components)
			{
				delete components;
			}
		}

		// ประกาศตัวแปรปุ่มต่างๆ
	private: System::Windows::Forms::Button^ btnGeneral;
	private: System::Windows::Forms::Button^ btnWater;
	private: System::Windows::Forms::Button^ btnToilet;
	private: System::Windows::Forms::Button^ btnPain;
	private: System::Windows::Forms::Button^ btnEmergency;
	private: System::Windows::Forms::Label^ lblStatus;
	private: System::ComponentModel::Container^ components;

		   // ==========================================
		   // 🔴🔴 ตั้งค่า LINE API 🔴🔴
		   // ==========================================

		   // ใส่ Token ของคุณที่นี่
		   System::String^ CHANNEL_TOKEN = System::Environment::GetEnvironmentVariable("LINE_CHANNEL_TOKEN");
		   System::String^ USER_ID = System::Environment::GetEnvironmentVariable("LINE_USER_ID");

		   // ==========================================

		   // ⭐ ฟังก์ชันส่งข้อความเข้า LINE (แก้บั๊ก Array และภาษาไทย) ⭐
		   void SendToLine(System::String^ msg) {
			   try {
				   WebClient^ client = gcnew WebClient();

				   // 1. ตั้งค่า Header ให้เป็น UTF-8
				   client->Headers->Add("Content-Type", "application/json; charset=utf-8");
				   client->Headers->Add("Authorization", "Bearer " + CHANNEL_TOKEN);

				   // สร้าง JSON String
				   System::String^ jsonBody = "{\"to\":\"" + USER_ID + "\",\"messages\":[{\"type\":\"text\",\"text\":\"" + msg + "\"}]}";

				   // 2. ⭐ ใช้ cli::array เพื่อแก้ Error แดง (E0442)
				   cli::array<System::Byte>^ data = System::Text::Encoding::UTF8->GetBytes(jsonBody);

				   // 3. ส่งข้อมูลแบบ UploadData
				   client->UploadData("https://api.line.me/v2/bot/message/push", "POST", data);

				   // แจ้งเตือนสถานะสำเร็จ
				   lblStatus->Text = L"สถานะ: ส่งข้อความสำเร็จ!";
				   lblStatus->ForeColor = System::Drawing::Color::Green;
			   }
			   catch (System::Exception^ ex) {
				   lblStatus->Text = L"Error: ส่งไม่ไป! (เช็คเน็ตหรือลองเพิ่มเพื่อนบอทใหม่)";
				   lblStatus->ForeColor = System::Drawing::Color::Red;
				   MessageBox::Show(ex->Message);
			   }
		   }

#pragma region Windows Form Designer generated code
		   void InitializeComponent(void)
		   {
			   this->btnGeneral = (gcnew System::Windows::Forms::Button());
			   this->btnWater = (gcnew System::Windows::Forms::Button());
			   this->btnToilet = (gcnew System::Windows::Forms::Button());
			   this->btnPain = (gcnew System::Windows::Forms::Button());
			   this->btnEmergency = (gcnew System::Windows::Forms::Button());
			   this->lblStatus = (gcnew System::Windows::Forms::Label());
			   this->SuspendLayout();

			   // 1. ปุ่มเรียกทั่วไป (สีเขียว)
			   this->btnGeneral->BackColor = System::Drawing::Color::LightGreen;
			   this->btnGeneral->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Bold));
			   this->btnGeneral->Location = System::Drawing::Point(30, 30);
			   this->btnGeneral->Name = L"btnGeneral";
			   this->btnGeneral->Size = System::Drawing::Size(180, 90);
			   this->btnGeneral->TabIndex = 0;
			   this->btnGeneral->Text = L"1. เรียกทั่วไป\n(มาหาหน่อย)";
			   this->btnGeneral->UseVisualStyleBackColor = false;
			   this->btnGeneral->Click += gcnew System::EventHandler(this, &MyForm333::btnGeneral_Click);

			   // 2. ปุ่มน้ำ/อาหาร (สีฟ้า)
			   this->btnWater->BackColor = System::Drawing::Color::LightSkyBlue;
			   this->btnWater->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Bold));
			   this->btnWater->Location = System::Drawing::Point(230, 30);
			   this->btnWater->Name = L"btnWater";
			   this->btnWater->Size = System::Drawing::Size(180, 90);
			   this->btnWater->TabIndex = 1;
			   this->btnWater->Text = L"2. น้ำ / อาหาร";
			   this->btnWater->UseVisualStyleBackColor = false;
			   this->btnWater->Click += gcnew System::EventHandler(this, &MyForm333::btnWater_Click);

			   // 3. ปุ่มห้องน้ำ (สีส้ม)
			   this->btnToilet->BackColor = System::Drawing::Color::Orange;
			   this->btnToilet->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Bold));
			   this->btnToilet->Location = System::Drawing::Point(30, 140);
			   this->btnToilet->Name = L"btnToilet";
			   this->btnToilet->Size = System::Drawing::Size(180, 90);
			   this->btnToilet->TabIndex = 2;
			   this->btnToilet->Text = L"3. เข้าห้องน้ำ\n(ขับถ่าย)";
			   this->btnToilet->UseVisualStyleBackColor = false;
			   this->btnToilet->Click += gcnew System::EventHandler(this, &MyForm333::btnToilet_Click);

			   // 4. ปุ่มปวด/ไม่สบาย (สีชมพู)
			   this->btnPain->BackColor = System::Drawing::Color::Pink;
			   this->btnPain->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Bold));
			   this->btnPain->Location = System::Drawing::Point(230, 140);
			   this->btnPain->Name = L"btnPain";
			   this->btnPain->Size = System::Drawing::Size(180, 90);
			   this->btnPain->TabIndex = 3;
			   this->btnPain->Text = L"4. ปวด / ไม่สบาย";
			   this->btnPain->UseVisualStyleBackColor = false;
			   this->btnPain->Click += gcnew System::EventHandler(this, &MyForm333::btnPain_Click);

			   // 5. ปุ่มฉุกเฉิน (สีแดง ใหญ่สุด)
			   this->btnEmergency->BackColor = System::Drawing::Color::Red;
			   this->btnEmergency->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 20, System::Drawing::FontStyle::Bold));
			   this->btnEmergency->ForeColor = System::Drawing::Color::White;
			   this->btnEmergency->Location = System::Drawing::Point(30, 250);
			   this->btnEmergency->Name = L"btnEmergency";
			   this->btnEmergency->Size = System::Drawing::Size(380, 100);
			   this->btnEmergency->TabIndex = 4;
			   this->btnEmergency->Text = L"🚨 5. ฉุกเฉิน !!!";
			   this->btnEmergency->UseVisualStyleBackColor = false;
			   this->btnEmergency->Click += gcnew System::EventHandler(this, &MyForm333::btnEmergency_Click);

			   // Label สถานะ
			   this->lblStatus->AutoSize = true;
			   this->lblStatus->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12));
			   this->lblStatus->Location = System::Drawing::Point(30, 370);
			   this->lblStatus->Name = L"lblStatus";
			   this->lblStatus->Size = System::Drawing::Size(150, 20);
			   this->lblStatus->TabIndex = 5;
			   this->lblStatus->Text = L"สถานะ: พร้อมใช้งาน";

			   // ตั้งค่า Form
			   this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			   this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			   this->ClientSize = System::Drawing::Size(450, 420);
			   this->Controls->Add(this->lblStatus);
			   this->Controls->Add(this->btnEmergency);
			   this->Controls->Add(this->btnPain);
			   this->Controls->Add(this->btnToilet);
			   this->Controls->Add(this->btnWater);
			   this->Controls->Add(this->btnGeneral);
			   this->Name = L"MyForm333";
			   this->Text = L"Nurse Call System";
			   this->ResumeLayout(false);
			   this->PerformLayout();
		   }
#pragma endregion

		   // ==========================================
		   // ส่วนการทำงาน (เรียกใช้ฟังก์ชัน SendToLine)
		   // ==========================================
	private: System::Void btnGeneral_Click(System::Object^ sender, System::EventArgs^ e) {
		SendToLine(L"ผู้ป่วยเรียกทั่วไป (รบกวนมาหาหน่อย)");
	}
	private: System::Void btnWater_Click(System::Object^ sender, System::EventArgs^ e) {
		SendToLine(L"ผู้ป่วยหิวน้ำ / ต้องการอาหาร");
	}
	private: System::Void btnToilet_Click(System::Object^ sender, System::EventArgs^ e) {
		SendToLine(L"ผู้ป่วยปวดท้อง / ต้องการเข้าห้องน้ำ");
	}
	private: System::Void btnPain_Click(System::Object^ sender, System::EventArgs^ e) {
		SendToLine(L"ผู้ป่วยรู้สึกปวด / ไม่สบายตัว");
	}
	private: System::Void btnEmergency_Click(System::Object^ sender, System::EventArgs^ e) {
		SendToLine(L"🚨 !!! ฉุกเฉิน !!! ช่วยด้วยด่วน !!! 🚨");
	}
	};
}